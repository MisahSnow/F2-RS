#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"
#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiStringSearch.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndDispatchByType3_82BC5A88);
DECLARE_REX_FUNC(ProcessAndReadConvertedValue_82BC59D0);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(sub_82BC5A30);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(sub_82BD2FF8);
DECLARE_REX_FUNC(sub_82BD3688);

namespace {

using namespace fable2::ui;
constexpr int64_t kTypeNames = kScriptConstants + 1744;
constexpr int64_t kStringErrors = -2112946176;
constexpr int64_t kIteratorConstants = -2113273856;
constexpr int64_t kStringFunctions = -2101542912;
constexpr int64_t kIterator = kStringFunctions + 14992;

struct OptionalArgument { uint64_t address; uint32_t top, tag; bool present; };
struct SearchPosition { uint64_t position, raw_offset, offset; };
struct LiteralTail { uint64_t subject, pattern, end; int64_t difference; uint32_t last_pattern_byte; };
struct PatternSearch { uint64_t limit, start, pattern; uint32_t marker; bool anchored; };
struct OffsetStep { uint64_t next; bool has_next; };
struct SearchBounds { uint32_t slot; uint64_t next; int64_t first, last; };
struct IteratorUpvalue { uint32_t frame, closure_slot, closure, count, tag, value; uint64_t address; };
struct IteratorUpdate { int64_t integer; uint64_t top; uint32_t bits, tag; IteratorUpvalue destination; };

extern "C" {
OptionalArgument fable2_ui_optional_argument(uint8_t*, uint32_t, uint32_t, uint32_t);
SearchPosition fable2_ui_string_find_start(uint64_t, uint32_t);
LiteralTail fable2_ui_string_find_tail(uint8_t*, uint64_t, uint64_t, uint32_t);
PatternSearch fable2_ui_string_search_init(uint8_t*, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t,
                                          uint64_t, bool);
void fable2_ui_string_search_reset(uint8_t*, uint32_t);
OffsetStep fable2_ui_string_search_advance(uint64_t, uint32_t, bool);
SearchBounds fable2_ui_string_search_results(uint8_t*, uint32_t, uint32_t, uint64_t, uint64_t, bool);
IteratorUpvalue fable2_ui_string_iterator_value(uint8_t*, uint32_t, uint32_t, uint64_t);
IteratorUpdate fable2_ui_string_iterator_advance(uint8_t*, uint32_t, uint32_t, uint64_t, bool, uint64_t);
uint32_t fable2_ui_string_iterator_init(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
}

struct SearchCall : ScriptFrame {
  void TypeError(uint64_t state, uint32_t index, uint32_t resume) const {
    ctx.r4.u64 = index;
    ctx.r5.u64 = REX_LOAD_U32(static_cast<uint32_t>(kTypeNames) + 16);
    ctx.r3.u64 = state;
    Call(sub_82BC68F0, resume);
  }

  void NilResult() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.r3.u64 = 1;
    REX_STORE_U32(ctx.r11.u32 + 4, 0);
    ctx.r10.u64 = fable2_ui_script_step_top(base, ctx.r30.u32, 8);
  }

  void Bounds(uint64_t start, uint64_t end, bool pattern) const {
    ctx.r11.u64 = start - ctx.r24.u64;
    const uint64_t end_offset = end - ctx.r24.u64;
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_string_search_results(base, ctx.r30.u32, ctx.r1.u32 + 80,
                                                       ctx.r11.u64, end_offset, pattern);
    ctx.r9.u64 = result.slot;
    ctx.r10.u64 = 3;
    ctx.f0.s64 = result.last;
    if (pattern) {
      ctx.r7.u64 = end_offset;
      ctx.r8.u64 = ctx.r11.u64 + 1;
      ctx.r6.s64 = result.first;
      ctx.f12.s64 = result.first;
      ctx.f13.f64 = static_cast<double>(result.last);
      ctx.f10.f64 = static_cast<double>(result.first);
      ctx.f11.f64 = static_cast<float>(ctx.f13.f64);
      ctx.f9.f64 = static_cast<float>(ctx.f10.f64);
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      ctx.r11.u64 = result.next;
    } else {
      ctx.r8.u64 = end_offset;
      ctx.r7.u64 = ctx.r11.u64 + 1;
      ctx.r6.s64 = result.last;
      ctx.r5.s64 = result.first;
      ctx.f13.s64 = result.first;
      ctx.f11.f64 = static_cast<double>(result.last);
      ctx.f12.f64 = static_cast<double>(result.first);
      ctx.f9.f64 = static_cast<float>(ctx.f11.f64);
      ctx.f10.f64 = static_cast<float>(ctx.f12.f64);
      ctx.r11.u64 = static_cast<uint32_t>(result.next - 8);
      ctx.r4.u64 = result.next;
      ctx.r3.u64 = 2;
    }
  }

  void FindLiteral() const {
    ctx.r26.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r11.u64 = ctx.r29.u64 - ctx.r31.u64;
    ctx.r28.u64 = ctx.r24.u64 + ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = ctx.r28.u64;
    } else {
      ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.gt) {
        NilResult();
        return;
      }
      ctx.r29.u64 = ctx.r26.u64 - 1;
      ctx.r31.u64 = ctx.r11.u64 - ctx.r29.u64;
      ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      for (; !ctx.cr0.eq;) {
        ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32);
        ctx.r5.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r28.u64;
        ctx.r4.s64 = ctx.r11.s8;
        Call(sub_82CA5E30, 0x82BD3880);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (ctx.cr6.eq) break;
        ctx.r8.u64 = ctx.r3.u64 + 1;
        const auto tail = fable2_ui_string_find_tail(base, ctx.r8.u64, ctx.r27.u64 + 1, ctx.r29.u32);
        ctx.r10.u64 = tail.pattern;
        ctx.r11.u64 = tail.subject;
        ctx.r9.s64 = tail.difference;
        if (ctx.r29.u32 != 0) {
          ctx.r6.u64 = tail.last_pattern_byte;
          ctx.r7.u64 = tail.end;
          ctx.cr0.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
        }
        ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = ctx.r8.u64 - 1;
          break;
        }
        ctx.r11.u64 = ctx.r28.u64 - ctx.r8.u64;
        ctx.r28.u64 = ctx.r8.u64;
        ctx.r31.u64 += ctx.r11.u64;
        ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      }
      if (!ctx.cr6.eq || ctx.r3.u32 == 0) {
        NilResult();
        return;
      }
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      NilResult();
      return;
    }
    Bounds(ctx.r11.u64, ctx.r11.u64 + ctx.r26.u64, false);
  }

  void FindPattern() const {
    const uint32_t match_state = ctx.r1.u32 + 96;
    const auto search = fable2_ui_string_search_init(base, match_state, ctx.r30.u32, ctx.r24.u64,
                                                    ctx.r29.u64, ctx.r31.u64, ctx.r27.u64, true);
    ctx.cr6.compare<uint32_t>(search.marker, '^', ctx.xer);
    ctx.r28.u64 = search.anchored;
    ctx.r27.u64 = search.pattern;
    ctx.r31.u64 = search.start;
    ctx.r11.u64 = search.limit;
    while (true) {
      fable2_ui_string_search_reset(base, match_state);
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      Call(sub_82BD2FF8, 0x82BD39BC);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) break;
      ctx.r11.u64 = REX_LOAD_U32(match_state + 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
      const auto step = fable2_ui_string_search_advance(ctx.r31.u64, ctx.r11.u32, search.anchored);
      ctx.r31.u64 = step.next;
      if (ctx.cr6.lt) ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
      if (!step.has_next) {
        NilResult();
        return;
      }
    }
    ctx.cr6.compare<int32_t>(ctx.r26.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64;
      Call(sub_82BD3688, 0x82BD3A74);
      return;
    }
    Bounds(ctx.r31.u64, ctx.r5.u64, true);
    Call(sub_82BD3688, 0x82BD3A60);
    ctx.r3.u64 += 2;
  }

  void Find() const {
    Enter(__savegprlr_24, 0x82BD3728, 448);
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    Argument(ctx.r30.u64, 1, ProcessAndDispatchByType3_82BC5A88, 0x82BD3740);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.cr6.compare<uint32_t>(ctx.r24.u32, 0, ctx.xer);
    ctx.r31.s64 = kTypeNames;
    if (ctx.cr6.eq) TypeError(ctx.r30.u64, 1, 0x82BD3764);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    Argument(ctx.r30.u64, 2, ProcessAndDispatchByType3_82BC5A88, 0x82BD3774);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    if (ctx.cr6.eq) TypeError(ctx.r30.u64, 2, 0x82BD3790);

    const auto option = fable2_ui_optional_argument(base, ctx.r30.u32, 3, static_cast<uint32_t>(kMissing));
    ctx.r11.u64 = option.address;
    ctx.r10.u64 = option.top;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.s64 = kMissing;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = option.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      }
    }
    if (option.present) {
      Argument(ctx.r30.u64, 3, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD37D8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.lt) ctx.r11.u64 = ctx.r3.u64 + ctx.r29.u64;
    } else {
      ctx.r3.u64 = 1;
    }
    const auto start = fable2_ui_string_find_start(ctx.r3.u64, ctx.r29.u32);
    ctx.r3.u64 = start.position;
    ctx.xer.ca = ctx.r3.u32 > 0;
    ctx.cr0.compare<int32_t>(static_cast<int32_t>(start.raw_offset), 0, ctx.xer);
    ctx.r25.u64 = 0;
    if (!ctx.cr0.lt) ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(start.raw_offset), ctx.r29.u32, ctx.xer);
    ctx.r31.u64 = start.offset;
    ctx.cr6.compare<int32_t>(ctx.r26.s32, 0, ctx.xer);
    bool literal = false;
    if (!ctx.cr6.eq) {
      Argument(ctx.r30.u64, 4, sub_82BC5A30, 0x82BD381C);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      literal = !ctx.cr6.eq;
      if (!literal) {
        ctx.r11.s64 = kStringErrors;
        ctx.r3.u64 = ctx.r27.u64;
        ctx.r4.s64 = kStringErrors + 9816;
        Call(sub_82CA8BC8, 0x82BD3834);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        literal = ctx.cr6.eq;
      }
    }
    if (literal) FindLiteral();
    else FindPattern();
    Leave(__restgprlr_24, 448);
  }

  void FindIndices() const { ctx.r4.u64 = 1; Find(); }
  void MatchOnly() const { ctx.r4.u64 = 0; Find(); }

  void Collect(uint64_t state, uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(static_cast<uint32_t>(state) + 16);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = state;
      Call(ProcessLoopDispatch_8227B8B8, resume);
    }
  }

  IteratorUpvalue IteratorPattern(bool after_conversion) const {
    const auto slot = fable2_ui_string_iterator_value(base, ctx.r31.u32, 2, kMissing);
    ctx.r4.u64 = slot.address;
    ctx.cr6.compare<uint32_t>(slot.count, 2, ctx.xer);
    if (after_conversion) {
      ctx.r10.u64 = slot.closure_slot;
      ctx.r9.u64 = slot.count;
    } else {
      ctx.r10.u64 = slot.frame;
      ctx.r9.u64 = slot.closure_slot;
      ctx.r8.u64 = slot.count;
    }
    ctx.r11.u64 = slot.closure;
    return slot;
  }

  void IteratorNext() const {
    Enter(__savegprlr_26, 0x82BD3A98, 432);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.s64 = -10003;
    Call(ProcessAndDispatchByType3_82BC5A88, 0x82BD3AAC);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r26.s64 = kMissing;
    auto slot = IteratorPattern(false);
    ctx.r11.u64 = slot.tag;
    ctx.r27.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD3AF0);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        Collect(ctx.r31.u64, 0x82BD3B1C);
        slot = IteratorPattern(true);
        ctx.r11.u64 = slot.value;
        ctx.r30.u64 = ctx.r11.u64 + 16;
      } else {
        ctx.r30.u64 = ctx.r27.u64;
      }
    } else {
      ctx.r11.u64 = slot.value;
      ctx.r30.u64 = ctx.r11.u64 + 16;
    }
    const uint32_t match_state = ctx.r1.u32 + 96;
    const auto search = fable2_ui_string_search_init(base, match_state, ctx.r31.u32, ctx.r28.u64,
                                                    REX_LOAD_U32(ctx.r1.u32 + 80), 0, ctx.r30.u64, false);
    ctx.r11.u64 = search.limit;
    ctx.r4.s64 = -10005;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BD3B64);
    ctx.r10.u64 = REX_LOAD_U32(match_state + 4);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r28.u64;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r10.u32, ctx.xer);
    bool matched = false;
    while (!ctx.cr6.gt) {
      fable2_ui_string_search_reset(base, match_state);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      Call(sub_82BD2FF8, 0x82BD3B88);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        matched = true;
        break;
      }
      ctx.r11.u64 = REX_LOAD_U32(match_state + 4);
      ctx.r29.u64 += 1;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
    }
    if (!matched) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_26, 432);
      return;
    }
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r29.u32, ctx.xer);
    const bool empty = ctx.cr6.eq;
    ctx.fpscr.disableFlushMode();
    const auto update = fable2_ui_string_iterator_advance(base, ctx.r31.u32, ctx.r1.u32 + 80,
                                                          ctx.r5.u64 - ctx.r28.u64, empty, kMissing);
    ctx.f0.s64 = update.integer;
    ctx.f13.f64 = static_cast<double>(update.integer);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    ctx.r10.u64 = update.destination.address;
    ctx.r8.u64 = update.tag;
    ctx.r9.u64 = update.bits;
    ctx.r7.u64 = update.tag;
    ctx.r6.u64 = update.destination.count;
    // The iterator position is a number and needs no collector write barrier.
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 4, ctx.xer);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    Call(sub_82BD3688, 0x82BD3CA8);
    Leave(__restgprlr_26, 432);
  }

  uint64_t IteratorArgument(uint32_t index, bool initial) const {
    const uint64_t slot = uint64_t{REX_LOAD_U32(ctx.r31.u32 + 12)} + (index - 1) * 8;
    const auto top = REX_LOAD_U32(ctx.r31.u32 + 8);
    if (initial || index != 1) ctx.r11.u64 = slot - (index - 1) * 8;
    if (initial) ctx.r10.u64 = top;
    else if (index == 1) ctx.r11.u64 = top;
    else ctx.r10.u64 = top;
    ctx.r4.u64 = slot;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, top, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.s64 = kMissing;
    return REX_LOAD_U32(ctx.r4.u32 + 4);
  }

  void RequireIteratorString(uint32_t index, uint32_t convert, uint32_t collect, uint32_t error) const {
    const uint64_t tag = IteratorArgument(index, true);
    if (index == 1) {
      ctx.r10.u64 = tag;
      ctx.r11.s64 = kScriptConstants;
      ctx.r29.s64 = kTypeNames;
    } else {
      ctx.r11.u64 = tag;
    }
    ctx.cr6.compare<int32_t>(static_cast<int32_t>(tag), 4, ctx.xer);
    bool string = ctx.cr6.eq;
    if (!string) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      string = !ctx.cr6.eq;
      if (string) {
        Collect(ctx.r31.u64, collect);
        IteratorArgument(index, false);
      }
    }
    if (string) {
      const uint32_t value = REX_LOAD_U32(ctx.r4.u32);
      ctx.r11.u64 = uint64_t{value} + 16;
      ctx.xer.ca = value > UINT32_MAX - 16;
      ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      string = !ctx.cr0.eq;
    }
    if (!string) TypeError(ctx.r31.u64, index, error);
  }

  void IteratorCreate() const {
    Enter(__savegprlr_29, 0x82BD3CB8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kMissing;
    RequireIteratorString(1, 0x82BD3CF8, 0x82BD3D1C, 0x82BD3D4C);
    RequireIteratorString(2, 0x82BD3D78, 0x82BD3D9C, 0x82BD3DD0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.u64 = ctx.r11.u64 + 16;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.lt) ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r9.u32, ctx.xer);
    ctx.r10.s64 = kIteratorConstants;
    ctx.r9.u64 = 3;
    ctx.r8.s64 = kStringFunctions;
    ctx.r5.u64 = 3;
    ctx.fpscr.disableFlushMode();
    const uint32_t bits = REX_LOAD_U32(ctx.r10.u32 - 27468);
    ctx.f0.f64 = std::bit_cast<float>(bits);
    ctx.r11.u64 = fable2_ui_string_iterator_init(base, ctx.r31.u32, bits);
    ctx.r7.u64 = ctx.r11.u64 + 8;
    ctx.r4.s64 = kIterator;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessApply_8227B7E0, 0x82BD3E50);
    ctx.r3.u64 = 1;
    Leave(__restgprlr_29, 112);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)     \
  extern "C" REX_FUNC(symbol) {                        \
    if (fable2::functrace::enabled()) {                \
      __imp__##symbol(ctx, base);                      \
      return;                                         \
    }                                                 \
    SearchCall{{{ctx, base}}}.operation();              \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiStringSearch.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
