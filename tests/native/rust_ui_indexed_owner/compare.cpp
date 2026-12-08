#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"

#include <sys/mman.h>

#include <cstdio>
#include <cstring>
#include <random>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol)
#include "core/hotfunc/ui/RustUiIndexedOwner.inc"
#undef UI_CALLEE
#undef UI_ENTRY

namespace {

constexpr uint32_t kStack = 0xc000;
constexpr uint32_t kState = 0x400;
constexpr uint32_t kLog = 0x800;
constexpr uint32_t kObject = 0x2000;
constexpr uint32_t kVtable = 0x3000;
constexpr uint32_t kNotify = REX_CODE_BASE + 0x500;
constexpr uint32_t kOtherNotify = kNotify + 4;
constexpr size_t kCompareBytes = 0x10000;
constexpr size_t kMappingSize = REX_IMAGE_BASE + REX_IMAGE_SIZE + 0x2000ULL;

struct CallbackFailure {
  uint32_t event;
};

enum Event : uint32_t {
  Release = 1,
  Insert,
  Remove,
  Notify,
  OtherNotify,
};

uint32_t Sample(uint8_t* base) { return REX_LOAD_U32(kState); }

void RecordCall(Event event, PPCContext& ctx, uint8_t* base) {
  const uint32_t count = REX_LOAD_U32(kLog);
  if (count >= 6) std::abort();
  const uint32_t at = kLog + 8 + 96 * count;
  REX_STORE_U32(kLog, count + 1);
  REX_STORE_U32(at, event);
  REX_STORE_U64(at + 8, ctx.lr);
  REX_STORE_U64(at + 16, ctx.r1.u64);
  REX_STORE_U64(at + 24, ctx.r3.u64);
  REX_STORE_U64(at + 32, ctx.r4.u64);
  REX_STORE_U64(at + 40, ctx.r5.u64);
  REX_STORE_U64(at + 48, ctx.r6.u64);
  REX_STORE_U64(at + 56, ctx.r8.u64);
  REX_STORE_U64(at + 64, ctx.r29.u64);
  REX_STORE_U64(at + 72, ctx.r30.u64);
  REX_STORE_U64(at + 80, ctx.r31.u64);
  REX_STORE_U64(at + 88, ctx.ctr.u64);
  if (Sample(base) % 16 == 12 + count % 4) throw CallbackFailure{event};
}

void NotifyEntry(Event event, PPCContext& ctx, uint8_t* base) {
  RecordCall(event, ctx, base);
  REX_STORE_U64(kState + 16, ctx.r4.u64 ^ ctx.r6.u64);
  ctx.r3.u64 = 0x123456789abcdef0ull;
  ctx.r9.u64 = 0xabcdef;
  ctx.cr6.compare<uint32_t>(2, 1, ctx.xer);
}

void FirstListener(PPCContext& ctx, uint8_t* base) { NotifyEntry(Notify, ctx, base); }
void SecondListener(PPCContext& ctx, uint8_t* base) { NotifyEntry(OtherNotify, ctx, base); }

uint8_t* MapGuest() {
  auto* base = static_cast<uint8_t*>(mmap(nullptr, kMappingSize, PROT_NONE,
                                         MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0));
  if (base == MAP_FAILED || mprotect(base, kCompareBytes, PROT_READ | PROT_WRITE) ||
      mprotect(base + REX_IMAGE_BASE + REX_IMAGE_SIZE, 0x2000, PROT_READ | PROT_WRITE)) {
    std::perror("mmap comparison guest");
    std::exit(1);
  }
  REX_LOOKUP_FUNC(base, kNotify) = FirstListener;
  REX_LOOKUP_FUNC(base, kOtherNotify) = SecondListener;
  return base;
}

struct Routine { uint32_t address; PPCFunc* reference; PPCFunc* native; };

#define UI_ENTRY(address, symbol, operation) {address, __imp__##symbol, symbol},
#define UI_CALLEE(symbol)
constexpr Routine kRoutines[]{
#include "core/hotfunc/ui/RustUiIndexedOwner.inc"
};
#undef UI_CALLEE
#undef UI_ENTRY

void Prepare(unsigned sample, PPCContext& ctx, uint8_t* base, std::mt19937_64& random) {
  for (uint32_t at = 0; at < kCompareBytes; at += 8) {
    const uint64_t value = random();
    std::memcpy(base + at, &value, sizeof(value));
  }
  const uint64_t upper = sample & 4 ? 0xffffffff00000000ull : random() & 0xffffffff00000000ull;
  const uint32_t object = kObject + sample % 4;
  ctx.r1.u64 = upper | (kStack - sample % 8);
  ctx.r3.u64 = upper | object;
  ctx.r4.u64 = random();
  ctx.r5.u64 = random();
  ctx.r6.u64 = random();
  ctx.r7.u64 = random();
  ctx.r8.u64 = random();
  ctx.r9.u64 = random();
  ctx.r10.u64 = random();
  ctx.r11.u64 = random();
  ctx.r29.u64 = random();
  ctx.r30.u64 = random();
  ctx.r31.u64 = random();
  ctx.ctr.u64 = random();
  ctx.lr = random();
  ctx.xer.so = sample & 1;
  REX_STORE_U32(kState, sample);
  REX_STORE_U32(kLog, 0);
  REX_STORE_U32(object + 492, kVtable);
  REX_STORE_U32(kVtable + 80, kNotify);
  REX_STORE_U32(kVtable + 84, kOtherNotify);
}

uint32_t Invoke(PPCFunc* fn, PPCContext& ctx, uint8_t* base) {
  try {
    fn(ctx, base);
    return 0;
  } catch (const CallbackFailure& error) {
    return error.event;
  }
}

[[noreturn]] void Fail(uint32_t address, unsigned sample, const char* kind, size_t at) {
  std::fprintf(stderr, "%08x sample %u %s mismatch at %#zx\n", address, sample, kind, at);
  std::exit(1);
}

}  // namespace

DEFINE_REX_FUNC(ProcessAndIndexedRegion2_823F9A78) {
  RecordCall(Release, ctx, base);
  for (const uint32_t offset : {32, 36, 40}) REX_STORE_U32(ctx.r3.u32 + offset, 0);
  ctx.r3.u64 ^= 0x5555000000000001ull;
  ctx.r4.u64 = 0xab;
  ctx.r5.u64 = 0x1234;
}

DEFINE_REX_FUNC(ProcessAndSerializeAndProcess_82BABEE8) {
  RecordCall(Insert, ctx, base);
  // The listener needs to be loaded after this call. Replace the vtable to
  // make a cached method or an early load observable.
  REX_STORE_U32(ctx.r3.u32 + 112, kVtable + 4);
  ctx.r3.u64 = 99;
  ctx.r4.u64 = 17;
  ctx.r9.u64 = 88;
}

DEFINE_REX_FUNC(sub_82BAC1C8) {
  if (REX_LOAD_U8(ctx.r8.u32) != 0) std::abort();
  RecordCall(Remove, ctx, base);
  switch (Sample(base) % 4) {
    case 0: REX_STORE_U8(ctx.r8.u32, 0); break;
    case 1: REX_STORE_U8(ctx.r8.u32, 1); break;
    case 2: REX_STORE_U8(ctx.r8.u32, 0x80); break;
    case 3: REX_STORE_U8(ctx.r8.u32, 0xff); break;
  }
  ctx.r3.u64 = 0x9abcdef000000000ull | Sample(base);
  ctx.r4.u64 = 0;
  ctx.r8.u64 = 0xdead;
  ctx.r11.u64 = 0x99;
}

int main() {
  auto* original_memory = MapGuest();
  auto* rust_memory = MapGuest();
  std::mt19937_64 random(0x82BA9698);
  constexpr unsigned kSamples = 128;
  unsigned cases = 0;
  unsigned exceptions = 0;
  for (const auto& routine : kRoutines) {
    if (routine.reference == routine.native) Fail(routine.address, 0, "linkage", 0);
    for (const bool tracing : {false, true}) {
      fable2::functrace::set_enabled(tracing);
      for (unsigned sample = 0; sample < kSamples; ++sample) {
        PPCContext original{};
        Prepare(sample, original, original_memory, random);
        PPCContext rust;
        std::memcpy(&rust, &original, sizeof(rust));
        std::memcpy(rust_memory, original_memory, kCompareBytes);
        const uint32_t expected = Invoke(routine.reference, original, original_memory);
        const uint32_t actual = Invoke(routine.native, rust, rust_memory);
        if (actual != expected) Fail(routine.address, sample, "callback exception", actual);
        if (std::memcmp(&original, &rust, sizeof(rust))) {
          const auto* left = reinterpret_cast<const uint8_t*>(&original);
          const auto* right = reinterpret_cast<const uint8_t*>(&rust);
          size_t at = 0;
          while (left[at] == right[at]) ++at;
          Fail(routine.address, sample, "register", at);
        }
        if (std::memcmp(original_memory, rust_memory, kCompareBytes)) {
          size_t at = 0;
          while (original_memory[at] == rust_memory[at]) ++at;
          Fail(routine.address, sample, "memory or callback trace", at);
        }
        ++cases;
        exceptions += actual != 0;
      }
    }
    std::printf("%08x matched %u native and %u traced inputs\n", routine.address, kSamples, kSamples);
  }
  munmap(original_memory, kMappingSize);
  munmap(rust_memory, kMappingSize);
  std::printf("Matched %u comparisons, including %u callback exceptions\n", cases, exceptions);
}
