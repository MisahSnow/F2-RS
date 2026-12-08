#include "differential.h"

#include <algorithm>
#include <array>
#include <string_view>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol)
#include "core/hotfunc/ui/RustUiPaths.inc"
#undef UI_CALLEE
#undef UI_ENTRY

namespace {

constexpr uint32_t kSample = 0x800;
constexpr uint32_t kLog = 0x900;
constexpr uint32_t kInput = 0x4100;
constexpr uint32_t kOutput = 0x4200;
constexpr uint32_t kSource = 0x5200;
constexpr uint32_t kCopy = 0x8200;

#define UI_ENTRY(address, symbol, operation) {address, __imp__##symbol, symbol},
#define UI_CALLEE(symbol)
constexpr ui_fixture::Routine kRoutines[]{
#include "core/hotfunc/ui/RustUiPaths.inc"
};
#undef UI_CALLEE
#undef UI_ENTRY

void Log(uint32_t event, PPCContext& ctx, uint8_t* base) {
  const uint32_t count = REX_LOAD_U32(kLog);
  const uint32_t at = kLog + 8 + count * 128;
  REX_STORE_U32(kLog, count + 1);
  REX_STORE_U32(at, event);
  REX_STORE_U32(at + 4, ctx.cr0.raw() | (ctx.cr6.raw() << 8) | (ctx.xer.ca << 16));
  size_t offset = 8;
  for (auto value : {ctx.r1.u64, ctx.r3.u64, ctx.r4.u64, ctx.r5.u64, ctx.r8.u64,
                     ctx.r9.u64, ctx.r10.u64, ctx.r11.u64, ctx.r29.u64, ctx.r30.u64,
                     ctx.r31.u64, ctx.lr}) {
    REX_STORE_U64(at + offset, value);
    offset += 8;
  }
  if (REX_LOAD_U32(kSample) / 16 == event) throw ui_fixture::CallbackFailure{event};
}

void Setup(ui_fixture::Routine, unsigned sample, PPCContext& ctx, uint8_t* base) {
  constexpr std::array<std::string_view, 16> paths{
      "", "file", "file.txt", "a/b/c", "a\\b/c.dat", "a/b\\c.cfg", "a/b/",
      "a\\b\\", ".", ".dot", "dots.a.b.", "/x", "\\x", ".\\/", "x\x80", "f\\.a/b",
  };
  const auto path = paths[sample % paths.size()];
  // Address 0 remains mapped and can hold a nonempty byte buffer.
  const uint32_t source = sample & 0x20 ? 0 : kSource + sample % 4;
  const uint32_t input = kInput + sample % 4;
  const uint32_t output = kOutput + sample % 4;
  if (!path.empty()) std::memcpy(base + source, path.data(), path.size());
  ctx.r3.u32 = output;
  ctx.r4.u32 = input;
  REX_STORE_U32(kSample, sample);
  REX_STORE_U32(kLog, 0);
  REX_STORE_U32(input, source);
  REX_STORE_U16(input + 4, path.size());
}

}  // namespace

DEFINE_REX_FUNC(StringInsert_82BA8850) {
  if (REX_LOAD_U32(ctx.r3.u32) || REX_LOAD_U16(ctx.r3.u32 + 4) || REX_LOAD_U16(ctx.r3.u32 + 6)) {
    std::abort();
  }
  Log(1, ctx, base);
  ctx.r10.u64 = 0xabc;
  ctx.r11.u64 = 0xdef;
}

DEFINE_REX_FUNC(ProcessAndCompareAndProcess_82BA8AC8) {
  Log(2, ctx, base);
  const uint32_t count = REX_LOAD_U16(ctx.r4.u32 + 4);
  const uint32_t written = (REX_LOAD_U32(kSample) & 0x40) ? count / 3 : count;
  std::memcpy(base + kCopy, base + REX_LOAD_U32(ctx.r4.u32), written);
  REX_STORE_U32(ctx.r3.u32, kCopy);
  REX_STORE_U16(ctx.r3.u32 + 4, written);
  ctx.r10.u64 = 0x81;
}

DEFINE_REX_FUNC(EraseByteFromBuffer_82BA8938) {
  Log(3, ctx, base);
  const uint32_t count = REX_LOAD_U16(ctx.r3.u32 + 4);
  const uint32_t skip = std::min(count, ctx.r5.u32);
  auto* data = base + REX_LOAD_U32(ctx.r3.u32);
  std::memmove(data, data + skip, count - skip);
  data[count - skip] = 0;
  REX_STORE_U16(ctx.r3.u32 + 4, count - skip);
}

DEFINE_REX_FUNC(MemMove_SdkRuntime_82CAA2E0) {
  Log(4, ctx, base);
  std::memmove(base + ctx.r3.u32, base + ctx.r4.u32, ctx.r5.u32);
  ctx.r4.u64 = 0x123;
  ctx.r5.u64 = 9;
}

int main() {
  ui_fixture::Compare(kRoutines, {{0, 0x10000}}, 128, Setup, [](uint8_t*) {});
}
