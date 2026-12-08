#pragma once

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"

#include <sys/mman.h>

#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <random>

namespace ui_fixture {

struct Routine { uint32_t address; PPCFunc* reference; PPCFunc* native; };
struct CallbackFailure { uint32_t event; };
struct Window { size_t start, size; };

constexpr size_t kMapSize = 0x1'0000'0000ULL;
constexpr uint32_t kDispatchTable = REX_IMAGE_BASE + REX_IMAGE_SIZE;
constexpr uint32_t kStack = 0xc000;

[[noreturn]] inline void Fail(uint32_t address, unsigned sample, const char* kind, size_t at) {
  std::fprintf(stderr, "%08x sample %u %s mismatch at %#zx\n", address, sample, kind, at);
  std::exit(1);
}

inline void Map(uint8_t* base, Window window) {
  if (mprotect(base + window.start, window.size, PROT_READ | PROT_WRITE)) {
    std::perror("mprotect comparison guest");
    std::exit(1);
  }
}

inline uint8_t* CreateGuest(std::initializer_list<Window> windows) {
  auto* base = static_cast<uint8_t*>(mmap(nullptr, kMapSize, PROT_NONE,
                                         MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0));
  if (base == MAP_FAILED) {
    std::perror("mmap comparison guest");
    std::exit(1);
  }
  for (auto window : windows) Map(base, window);
  return base;
}

inline uint32_t Invoke(PPCFunc* fn, PPCContext& ctx, uint8_t* base) {
  try {
    fn(ctx, base);
    return 0;
  } catch (const CallbackFailure& error) {
    return error.event;
  }
}

inline void Seed(PPCContext& ctx, std::mt19937_64& random, unsigned sample) {
  ctx.r1.u64 = (random() & 0xffffffff00000000ull) | (kStack - sample % 8);
  for (auto* reg : {&ctx.r2, &ctx.r3, &ctx.r4, &ctx.r5, &ctx.r6, &ctx.r7, &ctx.r8, &ctx.r9, &ctx.r10,
                    &ctx.r11, &ctx.r12, &ctx.r21, &ctx.r22, &ctx.r23, &ctx.r24, &ctx.r25, &ctx.r26,
                    &ctx.r27, &ctx.r28, &ctx.r29, &ctx.r30, &ctx.r31}) {
    reg->u64 = random();
  }
  ctx.lr = random();
  ctx.ctr.u64 = random();
  ctx.xer.so = sample & 1;
  ctx.xer.ca = sample & 2;
  ctx.cr0.compare<int32_t>(static_cast<int32_t>(random()), 0, ctx.xer);
  ctx.cr6.compare<int32_t>(static_cast<int32_t>(random()), 0, ctx.xer);
}

template <size_t N, typename Setup, typename Register>
void Compare(const Routine (&routines)[N], std::initializer_list<Window> windows,
             unsigned samples, Setup setup, Register register_functions, bool both_paths = true) {
  auto* original_memory = CreateGuest(windows);
  auto* rust_memory = CreateGuest(windows);
  register_functions(original_memory);
  register_functions(rust_memory);
  std::mt19937_64 random(routines[0].address);
  unsigned cases = 0, exceptions = 0;
  for (const auto routine : routines) {
    if (routine.reference == routine.native) Fail(routine.address, 0, "linkage", 0);
    for (const bool trace : {false, true}) {
      if (trace && !both_paths) break;
      fable2::functrace::set_enabled(trace);
      for (unsigned sample = 0; sample < samples; ++sample) {
        for (auto [start, size] : windows) {
          for (size_t at = start; at < start + size; at += 8) {
            const uint64_t value = random();
            std::memcpy(original_memory + at, &value, sizeof(value));
          }
        }
        PPCContext original{};
        Seed(original, random, sample);
        setup(routine, sample, original, original_memory);
        PPCContext rust;
        std::memcpy(&rust, &original, sizeof(rust));
        for (auto [start, size] : windows) {
          std::memcpy(rust_memory + start, original_memory + start, size);
        }
        const uint32_t expected = Invoke(routine.reference, original, original_memory);
        const uint32_t actual = Invoke(routine.native, rust, rust_memory);
        if (actual != expected) Fail(routine.address, sample, "callback exception", actual);
        if (std::memcmp(&original, &rust, sizeof(rust))) {
          const auto* left = reinterpret_cast<const uint8_t*>(&original);
          const auto* right = reinterpret_cast<const uint8_t*>(&rust);
          size_t at = 0;
          while (left[at] == right[at]) ++at;
          std::fprintf(stderr, "expected byte %02x, got %02x\n", left[at], right[at]);
          Fail(routine.address, sample, "register", at);
        }
        for (auto [start, size] : windows) {
          if (std::memcmp(original_memory + start, rust_memory + start, size)) {
            size_t at = start;
            while (original_memory[at] == rust_memory[at]) ++at;
            std::fprintf(stderr, "expected byte %02x, got %02x\n", original_memory[at], rust_memory[at]);
            Fail(routine.address, sample, "memory or callback trace", at);
          }
        }
        ++cases;
        exceptions += actual != 0;
      }
    }
    std::printf("%08x matched %u native and %u traced inputs\n", routine.address, samples,
                both_paths ? samples : 0);
  }
  munmap(original_memory, kMapSize);
  munmap(rust_memory, kMapSize);
  std::printf("Matched %u comparisons, including %u callback exceptions\n", cases, exceptions);
}

}  // namespace ui_fixture
