#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"

#include <sys/mman.h>

#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

#define UI_HOOK(address, symbol, replacement) \
  DECLARE_REX_FUNC(symbol);                    \
  extern "C" REX_FUNC(replacement);
#define UI_CALLEE(symbol, role)
#include "core/hotfunc/ui/RustUiMenu.inc"
#undef UI_CALLEE
#undef UI_HOOK

namespace {

constexpr uint32_t kStack = 0x12000;
constexpr uint32_t kMenu = 0x21000;
constexpr uint32_t kVector = 0x31000;
constexpr uint32_t kRecords = 0x41000;
constexpr uint32_t kSentinel = 0x51000;
constexpr uint32_t kExisting = 0x51100;
constexpr uint32_t kAllocation = 0x61000;
constexpr uint32_t kMessage = 0x71000;
constexpr uint32_t kTrace = 0x81000;
constexpr uint32_t kTimer = kTrace + 8;
constexpr uint32_t kAllocOverride = kTrace + 16;
constexpr uint32_t kOperationCount = kTrace + 20;
constexpr uint32_t kOutputCount = kTrace + 24;
constexpr uint32_t kOperations = kTrace + 0x100;
constexpr uint32_t kOutputs = kTrace + 0x600;
constexpr uint32_t kOrigin = static_cast<uint32_t>(-2092367872) + 28352;
constexpr uint32_t kFrequency = kOrigin + 8;
constexpr uint32_t kDefault = static_cast<uint32_t>(-2113273856) - 27468;
constexpr size_t kMappingSize = 0x1'0000'1000ULL;
constexpr size_t kBytes = 0x3000;
constexpr std::array kRegions{
    0u, 0x10000u, kMenu, kVector, kRecords, kSentinel, kAllocation, kMessage, kTrace,
    kOrigin & ~0xfffu, kDefault & ~0xfffu, 0xffffe000u,
};

bool reference_path = false;

void Stub(PPCContext& ctx, uint8_t* base, uint32_t tag) {
  const uint32_t count = REX_LOAD_U32(kOperationCount);
  const uint32_t start = kOperations + 24 * count;
  REX_STORE_U32(kOperationCount, count + 1);
  REX_STORE_U32(start, tag);
  REX_STORE_U32(start + 4, ctx.lr);
  REX_STORE_U32(start + 8, ctx.r3.u32);
  REX_STORE_U32(start + 12, ctx.r4.u32);
  REX_STORE_U32(start + 16, ctx.r5.u32);
  REX_STORE_U32(start + 20, ctx.r6.u32);
}

struct Routine {
  const char* name;
  PPCFunc* reference;
  PPCFunc* replacement;
};

#define UI_HOOK(address, symbol, replacement) {#symbol, __imp__##symbol, replacement},
#define UI_CALLEE(symbol, role)
constexpr Routine kRoutines[] = {
#include "core/hotfunc/ui/RustUiMenu.inc"
};
#undef UI_CALLEE
#undef UI_HOOK

uint8_t* MapGuest() {
  auto* base = static_cast<uint8_t*>(mmap(nullptr, kMappingSize, PROT_NONE,
                                         MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0));
  if (base == MAP_FAILED) {
    std::perror("mmap");
    std::exit(1);
  }
  for (const auto address : kRegions) {
    if (mprotect(base + address, kBytes, PROT_READ | PROT_WRITE) != 0) {
      std::perror("mprotect");
      std::exit(1);
    }
  }
  return base;
}

void Initialize(const Routine& routine, PPCContext& ctx, uint8_t* base, unsigned sample) {
  const uint32_t type = sample % 5;
  constexpr std::array<uint32_t, 6> floats{0, 0x3F800000, 0xBF000000, 1, 0x7f801234, 0x7fc00001};
  constexpr std::array<uint64_t, 6> times{
      0, 0x8000000000000000ull, 0x7ff0000000000000ull,
      0x7ff8000000000002ull, std::bit_cast<uint64_t>(120.25), std::bit_cast<uint64_t>(-3.5),
  };
  const uint64_t timestamp = times[sample % times.size()];
  const uint64_t other_time = times[(sample + 2) % times.size()];
  REX_STORE_U32(kOperationCount, 0);
  REX_STORE_U32(kOutputCount, 0);
  REX_STORE_U64(kTimer, sample % 9 == 0 ? 0xFFFFFFFFFFFFF123ull : 55000 + sample);
  REX_STORE_U32(kDefault, floats[sample % floats.size()]);
  REX_STORE_U32(kDefault + 12, 0x3f800000);
  REX_STORE_U64(kOrigin, std::bit_cast<uint64_t>(1400.0));
  REX_STORE_U64(kFrequency, std::bit_cast<uint64_t>(31500.125));
  REX_STORE_U32(kAllocOverride, kAllocation);
  REX_STORE_U32(kMenu + 12, kSentinel);
  REX_STORE_U32(kMenu + 16, sample);
  REX_STORE_U32(kSentinel, kSentinel);
  REX_STORE_U32(kSentinel + 4, kSentinel);
  ctx.r3.u64 = kMenu;
  ctx.r4.u64 = kVector;
  ctx.r5.u64 = kMessage;
  ctx.r6.u64 = 7;
  ctx.r7.u64 = kVector;
  ctx.f1.u64 = timestamp;

  const std::string_view name = routine.name;
  if (name == "FrontMenu_InputEvent") {
    ctx.r3.u64 = kMenu + 8;
    ctx.r4.u64 = (uint64_t{kMenu + 8} << 32) | kSentinel;
    if (sample & 1) REX_STORE_U32(kSentinel + 4, kExisting);
    if (type == 4) REX_STORE_U32(kMenu + 16, 76677120 | 18724);
    if (type == 3) REX_STORE_U32(kAllocOverride, 0xfffffff8);
  } else if (name == "FrontMenu_PressBitDispatch") {
    REX_STORE_U16(kVector, sample & 1 ? 0x0104 : 0);
    ctx.r5.u64 = sample & 2 ? 0xFFFFFFFFFFFF0100ull : 0xabcdef0F00000008ull;
  } else {
    const unsigned count = type == 0 ? 0 : type == 4 ? 2 : 1;
    REX_STORE_U32(kVector + 4, kRecords);
    REX_STORE_U32(kVector + 8, kRecords + count * 72);
    const uint32_t input_type = type == 1 || type == 4 ? 13 : type == 2 ? 15 : 19;
    for (unsigned i = 0; i < count; ++i) {
      const uint32_t input = kRecords + i * 72;
      REX_STORE_U64(input + 64, sample & 8 ? other_time : timestamp);
      REX_STORE_U32(input + 44, i == 1 ? 15 : input_type);
      REX_STORE_U32(input + 12, floats[(sample + 1) % floats.size()]);
      REX_STORE_U32(input + 52, floats[(sample + 2) % floats.size()]);
      REX_STORE_U32(input + 40, sample);
      REX_STORE_U8(input + 8, 7);
    }
    if (sample & 4) {
      REX_STORE_U32(kSentinel, kExisting);
      REX_STORE_U32(kSentinel + 4, kExisting);
      REX_STORE_U32(kExisting, kSentinel);
      REX_STORE_U32(kExisting + 4, kSentinel);
      REX_STORE_U32(kExisting + 52, sample & 16 ? 14 : 0);
      REX_STORE_U8(kExisting + 16, sample & 32 ? 7 : 3);
    }
  }
}

void Fail(const Routine& routine, unsigned sample, const char* reason, size_t offset) {
  std::fprintf(stderr, "%s sample %u differs in %s at 0x%zx\n",
               routine.name, sample, reason, offset);
  std::exit(1);
}

}  // namespace

extern "C" REX_FUNC(FrontMenu_InputEvent) {
  if (reference_path) {
    __imp__FrontMenu_InputEvent(ctx, base);
  } else {
    fable2_rust_queue_menu_event(ctx, base);
  }
}

DEFINE_REX_FUNC(Allocate_OrDbgBreak_8221F388) {
  Stub(ctx, base, 1);
  ctx.r3.u64 = REX_LOAD_U32(kAllocOverride);
}

DEFINE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60) {
  Stub(ctx, base, 2);
  std::memmove(REX_RAW_ADDR(ctx.r3.u32), REX_RAW_ADDR(ctx.r4.u32), ctx.r5.u32);
}

DEFINE_REX_FUNC(GetTimebase_8221EB58) {
  Stub(ctx, base, 3);
  ctx.r11.u64 = REX_LOAD_U64(kTimer);
  REX_STORE_U64(ctx.r3.u32, ctx.r11.u64);
  ctx.r3.u64 = 1;
}

DEFINE_REX_FUNC(ProcessAndProcessAndProcess1642_82A666A8) {
  Stub(ctx, base, 4);
  const uint32_t node = ctx.r5.u32;
  const uint32_t next = REX_LOAD_U32(node);
  const uint32_t previous = REX_LOAD_U32(node + 4);
  REX_STORE_U32(previous, next);
  REX_STORE_U32(next + 4, previous);
  REX_STORE_U32(ctx.r4.u32 + 8, REX_LOAD_U32(ctx.r4.u32 + 8) - 1);
}

DEFINE_REX_FUNC(ProcessAndProcessAndProcess1934_829FA5E8) {
  Stub(ctx, base, 5);
  const uint32_t output = REX_LOAD_U32(kOutputCount);
  std::memcpy(REX_RAW_ADDR(kOutputs + output * 72), REX_RAW_ADDR(ctx.r4.u32), 72);
  REX_STORE_U32(kOutputCount, output + 1);
  ctx.r3.u64 = 1;
}

#define RECORD_CALL(symbol, tag)                 \
  DEFINE_REX_FUNC(symbol) { Stub(ctx, base, tag); }
RECORD_CALL(SetString_822F2020, 6)
RECORD_CALL(sub_826C3EF0, 7)
RECORD_CALL(sub_822F1F00, 8)
RECORD_CALL(sub_826C3FA8, 9)
RECORD_CALL(ProcessAndFreeAndProcess9_82171810, 10)
#undef RECORD_CALL

int main() {
  auto* left = MapGuest();
  auto* right = MapGuest();
  std::mt19937_64 random(0x82185C90);
  PPCContext fp{};
  const uint32_t fp_state = fp.fpscr.getcsr();
  fable2::functrace::set_enabled(false);
  constexpr unsigned kSamples = 128;

  for (const auto& routine : kRoutines) {
    if (routine.reference == routine.replacement) {
      Fail(routine, 0, "linkage", 0);
    }
    for (unsigned sample = 0; sample < kSamples; ++sample) {
      for (const auto region : kRegions) {
        for (size_t offset = 0; offset < kBytes; offset += sizeof(uint64_t)) {
          const auto bits = random();
          std::memcpy(left + region + offset, &bits, sizeof(bits));
        }
      }
      PPCContext initial{};
      initial.r1.u64 = kStack;
      initial.lr = random();
      initial.r25.u64 = random();
      initial.r26.u64 = random();
      initial.r27.u64 = random();
      initial.r28.u64 = random();
      initial.r29.u64 = random();
      initial.r30.u64 = random();
      initial.r31.u64 = random();
      initial.f30.u64 = random();
      initial.f31.u64 = random();
      initial.xer.so = sample & 1;
      initial.xer.ca = (sample >> 1) & 1;
      initial.fpscr.csr = (fp_state & ~PPCFPSCRRegister::FlushMask) |
                          (sample & 1 ? PPCFPSCRRegister::FlushMask : 0);
      Initialize(routine, initial, left, sample);
      for (const auto address : kRegions) {
        std::memcpy(right + address, left + address, kBytes);
      }
      PPCContext original, rust;
      std::memcpy(&original, &initial, sizeof(initial));
      std::memcpy(&rust, &initial, sizeof(initial));
      reference_path = true;
      original.fpscr.setcsr(original.fpscr.csr);
      routine.reference(original, left);
      const auto original_fp = original.fpscr.getcsr();
      reference_path = false;
      rust.fpscr.setcsr(rust.fpscr.csr);
      routine.replacement(rust, right);
      if (original_fp != rust.fpscr.getcsr()) {
        std::fprintf(stderr, "Original FP 0x%x, Rust FP 0x%x\n", original_fp, rust.fpscr.getcsr());
        Fail(routine, sample, "host FP state", 0);
      }
      for (size_t i = 0; i < sizeof(PPCContext); ++i) {
        if (reinterpret_cast<uint8_t*>(&original)[i] != reinterpret_cast<uint8_t*>(&rust)[i]) {
          Fail(routine, sample, "registers", i);
        }
      }
      for (const auto address : kRegions) {
        if (std::memcmp(left + address, right + address, kBytes) != 0) {
          for (size_t i = 0; i < kBytes; ++i) {
            if (left[address + i] != right[address + i]) {
              std::fprintf(stderr, "Original %02x, Rust %02x\n", left[address + i], right[address + i]);
              Fail(routine, sample, "memory", address + i);
            }
          }
        }
      }
    }
  }

  fp.fpscr.setcsr(fp_state);
  munmap(left, kMappingSize);
  munmap(right, kMappingSize);
  std::printf("Matched %zu mapped menu routines across %zu differential cases\n",
              std::size(kRoutines), std::size(kRoutines) * kSamples);
}
