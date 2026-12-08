#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"

#include <sys/mman.h>

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

#define DECLARE_STACK_ROUTINES(N)  \
  DECLARE_REX_FUNC(__savegprlr_##N); \
  DECLARE_REX_FUNC(__restgprlr_##N); \
  DECLARE_REX_FUNC(__savefpr_##N);   \
  DECLARE_REX_FUNC(__restfpr_##N)
DECLARE_STACK_ROUTINES(27);
DECLARE_STACK_ROUTINES(28);
DECLARE_STACK_ROUTINES(29);
DECLARE_STACK_ROUTINES(30);
DECLARE_STACK_ROUTINES(31);
#undef DECLARE_STACK_ROUTINES

namespace {

struct Routine {
  const char* name;
  bool floating_point;
  PPCFunc* reference;
  PPCFunc* replacement;
};

#define ROUTINE(NAME, SLOT, FP) { #NAME "_" #SLOT, FP, __imp__##NAME##_##SLOT, NAME##_##SLOT }
#define STACK_ROUTINES(N)                    \
  ROUTINE(__savegprlr, N, false),             \
  ROUTINE(__restgprlr, N, false),             \
  ROUTINE(__savefpr, N, true),                \
  ROUTINE(__restfpr, N, true)
constexpr Routine kRoutines[] = {
    STACK_ROUTINES(27), STACK_ROUTINES(28), STACK_ROUTINES(29),
    STACK_ROUTINES(30), STACK_ROUTINES(31),
};
#undef STACK_ROUTINES
#undef ROUTINE

constexpr uint64_t kGuestMappingSize = 0x1'0000'0000 + 4096;
constexpr uint32_t kStackRegion = 0x10000;
constexpr uint32_t kHighRegion = 0xffffe000;
constexpr uint32_t kBytes = 8192;
constexpr std::array<size_t, 3> kRegions{0, kStackRegion, kHighRegion};
constexpr std::array<uint32_t, 12> kStackTops{
    0x10800, 0x10808, 0x11010, 0x11000, 0x10803, 0x11007,
    0xfffffff8, 0xfffff018, 0x0000, 0x0008, 0x0010, 0x0003,
};

uint8_t* MapGuest() {
  auto* mapping = mmap(nullptr, kGuestMappingSize, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  if (mapping == MAP_FAILED) {
    std::perror("mmap");
    std::exit(1);
  }
  return static_cast<uint8_t*>(mapping);
}

void Require(bool condition, const Routine& routine, const char* field, unsigned sample) {
  if (condition) return;
  std::fprintf(stderr, "%s differs in %s for sample %u\n", routine.name, field, sample);
  std::abort();
}

}  // namespace

int main() {
  auto* reference = MapGuest();
  auto* replacement = MapGuest();
  std::mt19937_64 random(0x82ca2be0);
  fable2::functrace::set_enabled(false);
  PPCContext context{};
  const uint32_t initial_csr = context.fpscr.getcsr();
  constexpr unsigned kSamples = 192;

  for (const auto& routine : kRoutines) {
    Require(routine.reference != routine.replacement, routine, "linkage", 0);
    for (unsigned sample = 0; sample < kSamples; ++sample) {
      const uint64_t top = (random() & 0xffffffff00000000ull) | kStackTops[sample % kStackTops.size()];
      context.r1.u64 = top;
      context.r12.u64 = routine.floating_point ? top : random();
      context.lr = random();
      context.r26.u64 = random();
      context.r27.u64 = random();
      context.r28.u64 = random();
      context.r29.u64 = random();
      context.r30.u64 = random();
      context.r31.u64 = random();
      context.f26.u64 = random();
      context.f27.u64 = 1;                    // smallest positive subnormal
      context.f28.u64 = 0x7ff800000000001full;  // NaN with a nonzero payload
      context.f29.u64 = random();
      context.f30.u64 = 0x8000000000000000ull;  // negative zero
      context.f31.u64 = random();
      context.fpscr.csr = (initial_csr & ~PPCFPSCRRegister::FlushMask) |
                          (sample % 2 ? PPCFPSCRRegister::FlushMask : 0);
      for (const auto start : kRegions) {
        for (size_t offset = 0; offset < kBytes; offset += sizeof(uint64_t)) {
          const uint64_t bits = random();
          std::memcpy(reference + start + offset, &bits, sizeof(bits));
        }
        std::memcpy(replacement + start, reference + start, kBytes);
      }
      std::memset(reference + 0x1'0000'0000, 0xaa, 16);
      std::memset(replacement + 0x1'0000'0000, 0xaa, 16);

      PPCContext left, right;
      std::memcpy(&left, &context, sizeof(left));
      std::memcpy(&right, &context, sizeof(right));
      left.fpscr.setcsr(left.fpscr.csr);
      routine.reference(left, reference);
      const uint32_t reference_csr = left.fpscr.getcsr();
      right.fpscr.setcsr(right.fpscr.csr);
      routine.replacement(right, replacement);
      Require(reference_csr == right.fpscr.getcsr(), routine, "host FP state", sample);
      Require(std::memcmp(&left, &right, sizeof(left)) == 0, routine, "registers", sample);
      for (const auto start : kRegions) {
        Require(std::memcmp(reference + start, replacement + start, kBytes) == 0,
                routine, "guest memory", sample);
      }
      Require(std::memcmp(reference + 0x1'0000'0000, replacement + 0x1'0000'0000, 16) == 0,
              routine, "guest mapping end", sample);
    }
  }
  context.fpscr.setcsr(initial_csr);
  munmap(reference, kGuestMappingSize);
  munmap(replacement, kGuestMappingSize);
  std::printf("Matched %zu mapped routines across %zu differential cases\n",
              std::size(kRoutines), std::size(kRoutines) * kSamples);
}
