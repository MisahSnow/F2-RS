#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"

#include <array>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiStringLibrary.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndDispatchByType3_82BC5A88);
DECLARE_REX_FUNC(ProcessAndDispatchByType2_82BC5B30);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(sub_82BC67F0);
DECLARE_REX_FUNC(sub_82BC7568);
DECLARE_REX_FUNC(sub_82BC6D80);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess3_82BCBD48);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(ComputeHash_8227BA30);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);

namespace {

using namespace fable2::ui;
constexpr int64_t kEmptyStringBase = -2113929216;
constexpr int64_t kEmptyString = kEmptyStringBase + 3224;
constexpr int64_t kStringErrors = -2112946176;
constexpr uint32_t kBufferBytes = 512;

struct OptionalArgument { uint64_t address; uint32_t top, tag; bool present; };
struct StringRange { uint64_t first, last, count; bool valid; };
struct StringLength { uint32_t length; int64_t integer; double number; uint32_t slot; uint64_t next; };
struct ByteResults {
  std::array<uint32_t, 4> group;
  uint32_t last_byte, first_slot_of_group;
  uint64_t next;
};
struct StringBuffer { uint32_t cursor, runs, state; };
struct StringRun { uint32_t previous_cursor; uint64_t cursor; uint32_t written, input_byte, output_byte; };
struct PushedString { uint32_t previous_top; uint64_t next_top; uint32_t previous_runs; uint64_t next_runs; };
struct Collector { uint32_t global_state, current, threshold; };
struct ScriptInteger { double number; int64_t integer; };

extern "C" {
OptionalArgument fable2_ui_optional_argument(uint8_t*, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_string_position(uint64_t, uint32_t);
StringRange fable2_ui_string_range(uint64_t, uint64_t, uint32_t, bool);
StringLength fable2_ui_string_length_result(uint8_t*, uint32_t, uint32_t);
ByteResults fable2_ui_string_byte_results(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_string_buffer_init(uint8_t*, uint32_t, uint32_t);
StringBuffer fable2_ui_string_buffer_state(uint8_t*, uint32_t);
StringRun fable2_ui_string_buffer_write(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t fable2_ui_string_buffer_put(uint8_t*, uint32_t, uint32_t);
PushedString fable2_ui_string_push_run(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_string_merge_top(uint8_t*, uint32_t, uint32_t);
bool fable2_ui_string_combine_runs(uint32_t, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_string_record_merge(uint8_t*, uint32_t, uint32_t);
Collector fable2_ui_script_collector(uint8_t*, uint32_t);
ScriptInteger fable2_ui_script_integer(uint8_t*, uint32_t);
}

struct CaseEntry {
  uint32_t enter, read, type_error, flush, reduce, transform, collect, intern, join;
};

struct StringCall : ScriptFrame {
  void Read(uint64_t state, uint32_t spill, uint32_t resume, uint32_t error) const {
    ctx.r5.u64 = ctx.r1.u64 + spill;
    Argument(state, 1, ProcessAndDispatchByType3_82BC5A88, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r4.u64 = 1;
      ctx.r10.s64 = kScriptConstants + 1744;
      ctx.r3.u64 = state;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
      Call(sub_82BC68F0, error);
    }
  }

  bool Optional(uint32_t state, uint32_t argument, bool set_missing_base) const {
    const auto slot = fable2_ui_optional_argument(base, state, argument, static_cast<uint32_t>(kMissing));
    ctx.r11.u64 = slot.address;
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.lt) {
      if (set_missing_base) {
        ctx.r10.s64 = kScriptConstants;
        ctx.r9.s64 = kMissing;
      }
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, static_cast<uint32_t>(kMissing), ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = slot.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      }
    }
    return slot.present;
  }

  void Collect(uint64_t state, uint32_t resume) const {
    const auto collector = fable2_ui_script_collector(base, static_cast<uint32_t>(state));
    ctx.r11.u64 = collector.global_state;
    ctx.r10.u64 = collector.current;
    ctx.r9.u64 = collector.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = state;
      Call(ProcessLoopDispatch_8227B8B8, resume);
    }
  }

  void Length() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    Read(ctx.r31.u64, 80, 0x82BD1F10, 0x82BD1F30);
    ctx.fpscr.disableFlushMode();
    const auto length = fable2_ui_string_length_result(base, ctx.r31.u32, ctx.r1.u32 + 80);
    ctx.r10.u64 = 3;
    ctx.r9.u64 = length.slot;
    ctx.r8.s64 = length.integer;
    ctx.f0.s64 = length.integer;
    ctx.f13.f64 = length.number;
    ctx.f12.f64 = static_cast<float>(length.number);
    ctx.r11.u64 = static_cast<uint32_t>(length.next - 8);
    ctx.r7.u64 = length.next;
    ctx.r3.u64 = 1;
    LeaveInline(112, false);
  }

  void Substring() const {
    Enter(__savegprlr_28, 0x82BD1F88, 128);
    ctx.r30.u64 = ctx.r3.u64;
    Read(ctx.r30.u64, 80, 0x82BD1F9C, 0x82BD1FC0);
    ctx.r28.u64 = ctx.r3.u64;
    Argument(ctx.r30.u64, 2, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD1FCC);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r31.u64 = fable2_ui_string_position(ctx.r3.u64, ctx.r29.u32);
    uint64_t end = UINT64_MAX;
    if (Optional(ctx.r30.u32, 3, true)) {
      Argument(ctx.r30.u64, 3, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD202C);
      end = ctx.r3.u64;
    }
    end = fable2_ui_string_position(end, ctx.r29.u32);
    const auto range = fable2_ui_string_range(ctx.r31.u64, end, ctx.r29.u32, false);
    ctx.r31.u64 = range.first;
    ctx.r11.u64 = range.last;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r11.s32, ctx.xer);
    ctx.r3.u64 = ctx.r30.u64;
    if (range.valid) {
      ctx.r11.u64 = range.count - 1;
      ctx.r10.u64 = ctx.r28.u64 + range.first;
      ctx.r5.u64 = range.count;
      ctx.r4.u64 = ctx.r10.u64 - 1;
      Call(InsertHashEntry_8219CDA8, 0x82BD2078);
    } else {
      ctx.r11.s64 = kEmptyStringBase;
      ctx.r5.u64 = 0;
      ctx.r4.s64 = kEmptyString;
      Call(InsertHashEntry_8219CDA8, 0x82BD2094);
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_28, 128);
  }

  void FinishRun(uint32_t buffer_offset, uint32_t collect, uint32_t intern) const {
    const uint32_t buffer = ctx.r1.u32 + buffer_offset;
    ctx.r10.u64 = ctx.r1.u64 + buffer_offset + 12;
    ctx.r30.u64 = ctx.r11.u64 - ctx.r10.u64;
    ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r31.u64 = ctx.r3.u64;
      Collect(ctx.r31.u64, collect);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r4.u64 = ctx.r1.u64 + buffer_offset + 12;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ComputeHash_8227BA30, intern);
      const auto pushed = fable2_ui_string_push_run(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u32, buffer);
      ctx.r10.u64 = ctx.r1.u64 + buffer_offset + 12;
      ctx.r11.u64 = pushed.previous_top;
      ctx.r9.u64 = pushed.next_top;
      ctx.r8.u64 = pushed.previous_runs;
      ctx.r7.u64 = pushed.next_runs;
      ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    }
  }

  void FinishString(uint32_t offset, uint32_t flush, uint32_t join) const {
    const uint32_t buffer = ctx.r1.u32 + offset;
    if (flush) {
      ctx.r3.u64 = ctx.r1.u64 + offset;
      Call(sub_82BC7568, flush);
      ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    }
    ctx.r4.u64 = REX_LOAD_U32(buffer + 4);
    Call(sub_82BC6490, join);
    ctx.r3.u64 = 1;
  }

  void Reverse() const {
    Enter(__savegprlr_27, 0x82BD20A8, 672);
    ctx.r31.u64 = ctx.r3.u64;
    Read(ctx.r31.u64, 80, 0x82BD20BC, 0x82BD20E0);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    constexpr uint32_t buffer_offset = 96;
    const uint32_t buffer = ctx.r1.u32 + buffer_offset;
    fable2_ui_string_buffer_init(base, buffer, ctx.r31.u32);
    ctx.r10.u64 = 0;
    ctx.r11.u64 = ctx.r1.u64 + buffer_offset + 12;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);

    uint32_t remaining = ctx.r29.u32;
    if (remaining) ctx.r28.u64 = 4;
    while (remaining) {
      ctx.r29.u64 = remaining - 1;
      ctx.r10.u64 = ctx.r1.u64 + buffer_offset + 12 + kBufferBytes;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = ctx.r31.u64;
        FinishRun(buffer_offset, 0x82BD2144, 0x82BD2158);
        ctx.r3.u64 = ctx.r1.u64 + buffer_offset;
        Call(sub_82BC75D8, 0x82BD2188);
      }
      const auto run = fable2_ui_string_buffer_write(base, buffer, ctx.r27.u32, remaining, 3);
      remaining -= run.written;
      ctx.r29.u64 = remaining;
      ctx.r10.u64 = run.input_byte;
      ctx.r9.u64 = run.previous_cursor;
      ctx.r11.u64 = run.cursor;
      ctx.cr6.compare<uint32_t>(remaining, 0, ctx.xer);
      if (run.written > 1 || remaining) ctx.r31.u64 = REX_LOAD_U32(buffer + 8);
    }
    FinishString(buffer_offset, 0x82BD21B0, 0x82BD21BC);
    Leave(__restgprlr_27, 672);
  }

  void CaseMap(uint8_t operation, CaseEntry entry) const {
    Enter(__savegprlr_29, entry.enter, 656);
    ctx.r31.u64 = ctx.r3.u64;
    Read(ctx.r31.u64, 80, entry.read, entry.type_error);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    constexpr uint32_t buffer_offset = 96;
    const uint32_t buffer = ctx.r1.u32 + buffer_offset;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_string_buffer_init(base, buffer, ctx.r3.u32);
    ctx.r11.u64 = ctx.r1.u64 + buffer_offset + 12;
    ctx.r10.u64 = 0;
    ctx.r31.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);

    while (ctx.r31.u32 < ctx.r30.u32) {
      ctx.r10.u64 = ctx.r1.u64 + buffer_offset + 12 + kBufferBytes;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = ctx.r1.u64 + buffer_offset;
        Call(sub_82BC7568, entry.flush);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r3.u64 = ctx.r1.u64 + buffer_offset;
          Call(sub_82BC75D8, entry.reduce);
        }
      }
      const auto written = fable2_ui_string_buffer_write(
          base, buffer, ctx.r29.u32 + ctx.r31.u32, ctx.r30.u32 - ctx.r31.u32, operation);
      ctx.lr = entry.transform;
      ctx.r3.u64 = written.output_byte;
      ctx.r31.u64 += written.written;
      ctx.r9.u64 = written.previous_cursor;
      ctx.r11.u64 = written.cursor;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
    }
    if (ctx.r31.u32) ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    FinishRun(buffer_offset, entry.collect, entry.intern);
    FinishString(buffer_offset, 0, entry.join);
    Leave(__restgprlr_29, 656);
  }

  void Repeat() const {
    Enter(__savegprlr_29, 0x82BD2440, 656);
    ctx.r30.u64 = ctx.r3.u64;
    Read(ctx.r30.u64, 80, 0x82BD2454, 0x82BD2478);
    ctx.r29.u64 = ctx.r3.u64;
    Argument(ctx.r30.u64, 2, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD2484);
    ctx.r31.u64 = ctx.r3.u64;
    fable2_ui_string_buffer_init(base, ctx.r1.u32 + 96, ctx.r30.u32);
    ctx.r11.u64 = ctx.r1.u64 + 108;
    ctx.r10.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      do {
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r1.u64 + 96;
        --ctx.r31.u64;
        Call(sub_82BC7670, 0x82BD24BC);
        ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      } while (ctx.cr6.gt);
    }
    FinishString(96, 0x82BD24CC, 0x82BD24D8);
    Leave(__restgprlr_29, 656);
  }

  void ByteRegisters(const ByteResults& result, uint32_t count, uint64_t source, uint64_t first) const {
    ctx.r9.u64 = 3;
    const uint32_t groups = count & ~3u;
    const auto set_float = [](uint32_t byte, PPCRegister& raw, PPCRegister& real, PPCRegister& rounded) {
      raw.u64 = byte;
      real.f64 = static_cast<double>(byte);
      rounded.f64 = static_cast<double>(byte);
    };
    if (groups) {
      set_float(result.group[0], ctx.f0, ctx.f13, ctx.f12);
      set_float(result.group[1], ctx.f11, ctx.f10, ctx.f9);
      set_float(result.group[2], ctx.f8, ctx.f7, ctx.f6);
      set_float(result.group[3], ctx.f5, ctx.f4, ctx.f3);
      ctx.r5.u64 = result.group[2];
      ctx.r6.u64 = result.first_slot_of_group;
      ctx.r8.u64 = 0;
      ctx.r10.u64 = result.next;
      ctx.r11.u64 = source + first + groups;
      ctx.xer.ca = 1;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
    if (count != groups) {
      set_float(result.last_byte, ctx.f0, ctx.f13, ctx.f12);
      ctx.r10.u64 = source + first - 1;
      ctx.r11.u64 = static_cast<uint32_t>(result.next - 8);
      ctx.r8.u64 = ctx.r11.u64;
      ctx.r5.u64 = result.next;
      ctx.r6.u64 = result.last_byte;
    }
    ctx.r7.u64 = count;
    ctx.cr6.compare<int32_t>(count, count, ctx.xer);
  }

  void Bytes() const {
    Enter(__savegprlr_27, 0x82BD24F0, 176);
    ctx.r31.u64 = ctx.r3.u64;
    Read(ctx.r31.u64, 96, 0x82BD2504, 0x82BD2528);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 96);
    ctx.r30.s64 = kMissing;
    uint64_t start = 1;
    if (Optional(ctx.r31.u32, 2, false)) {
      Argument(ctx.r31.u64, 2, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD2574);
      start = fable2_ui_string_position(ctx.r3.u64, ctx.r29.u32);
    } else {
      ctx.r3.u64 = 1;
    }
    ctx.r28.u64 = start;
    uint64_t end = start;
    if (Optional(ctx.r31.u32, 3, false)) {
      Argument(ctx.r31.u64, 3, ProcessAndReadOrResolveValue_82BC6F00, 0x82BD25C8);
      end = ctx.r3.u64;
    }
    end = fable2_ui_string_position(end, ctx.r29.u32);
    const auto range = fable2_ui_string_range(start, end, ctx.r29.u32, true);
    ctx.r28.u64 = range.first;
    ctx.r11.u64 = range.last;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r11.s32, ctx.xer);
    if (!range.valid) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_27, 176);
      return;
    }
    ctx.r30.u64 = range.count;
    ctx.r9.s64 = kStringErrors;
    ctx.r29.s64 = kStringErrors + 9532;
    ctx.r10.u64 = ctx.r30.u64 + ctx.r28.u64;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD2630);
    }
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC6D80, 0x82BD2640);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_string_byte_results(
        base, ctx.r31.u32, ctx.r27.u32 + ctx.r28.u32 - 1, ctx.r30.u32, ctx.r1.u32 + 96);
    ByteRegisters(result, ctx.r30.u32, ctx.r27.u64, ctx.r28.u64);
    ctx.r3.u64 = ctx.r30.u64;
    Leave(__restgprlr_27, 176);
  }

  bool NumericSlot(uint64_t state, uint32_t argument, uint32_t spill,
                   uint32_t lookup, uint32_t convert) const {
    Argument(state, argument, GetIndexedPointer_82BC5448, lookup);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (ctx.cr6.eq) return true;
    ctx.r4.u64 = ctx.r1.u64 + spill;
    Call(ProcessAndCheckAndProcess3_82BCBD48, convert);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void Characters() const {
    Enter(__savegprlr_25, 0x82BD2770, 704);
    ctx.r30.u64 = ctx.r3.u64;
    constexpr uint32_t buffer_offset = 112;
    const uint32_t buffer = ctx.r1.u32 + buffer_offset;
    fable2_ui_string_buffer_init(base, buffer, ctx.r30.u32);
    ctx.r11.u64 = ctx.r1.u64 + buffer_offset + 12;
    ctx.r8.u64 = 0;
    ctx.r31.u64 = 1;
    const auto args = fable2_ui_script_argument_stack(base, ctx.r30.u32);
    ctx.r10.u64 = args.top;
    ctx.r9.u64 = args.bottom;
    ctx.r7.u64 = args.delta;
    ctx.xer.ca = args.carry;
    ctx.r27.s64 = args.count;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 1, ctx.xer);

    if (args.count >= 1) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r10.s64 = kStringErrors;
      ctx.r26.s64 = kScriptConstants + 1744;
      ctx.r25.s64 = kStringErrors + 9556;
      do {
        ctx.r28.u64 = 0;
        if (NumericSlot(ctx.r30.u64, ctx.r31.u32, 88, 0x82BD27C4, 0x82BD27D8)) {
          ctx.fpscr.disableFlushMode();
          const auto value = fable2_ui_script_integer(base, ctx.r3.u32);
          ctx.f0.f64 = value.number;
          ctx.f13.s64 = value.integer;
          REX_STORE_U64(ctx.r1.u32 + 80, ctx.f13.u64);
          ctx.r28.u64 = ctx.f13.u32;
          ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
        }
        if (ctx.r28.u32 == 0 && !NumericSlot(ctx.r30.u64, ctx.r31.u32, 96, 0x82BD280C, 0x82BD2820)) {
          ctx.r4.u64 = ctx.r31.u64;
          ctx.r5.u64 = REX_LOAD_U32(ctx.r26.u32 + 12);
          ctx.r3.u64 = ctx.r30.u64;
          Call(sub_82BC68F0, 0x82BD2838);
        }
        ctx.r29.u64 = ctx.r28.u32 & 0xff;
        ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r28.s32, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r5.u64 = ctx.r25.u64;
          ctx.r4.u64 = ctx.r31.u64;
          ctx.r3.u64 = ctx.r30.u64;
          Call(sub_82BC67F0, 0x82BD2854);
        }
        ctx.r11.u64 = REX_LOAD_U32(buffer);
        ctx.r10.u64 = ctx.r1.u64 + buffer_offset + 12 + kBufferBytes;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r1.u64 + buffer_offset;
          Call(sub_82BC7568, 0x82BD286C);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r3.u64 = ctx.r1.u64 + buffer_offset;
            Call(sub_82BC75D8, 0x82BD287C);
          }
        }
        ++ctx.r31.u64;
        ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r27.s32, ctx.xer);
        ctx.r11.u64 = fable2_ui_string_buffer_put(base, buffer, ctx.r29.u32);
        ctx.r10.u64 = static_cast<uint32_t>(ctx.r11.u64 - 1);
      } while (!ctx.cr6.gt);
      ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    }
    FinishRun(buffer_offset, 0x82BD28C8, 0x82BD28DC);
    FinishString(buffer_offset, 0, 0x82BD2914);
    Leave(__restgprlr_25, 704);
  }

  void Append() const {
    Enter(__savegprlr_23, 0x82BC7678, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r24.u64 = ctx.r31.u64 + 524;
      ctx.r25.u64 = 4;
      uint32_t remaining = ctx.r27.u32;
      while (remaining) {
        ctx.r27.u64 -= 1;
        const auto buffer = fable2_ui_string_buffer_state(base, ctx.r31.u32);
        ctx.r11.u64 = buffer.cursor;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r24.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r11.u64 -= ctx.r31.u64;
          ctx.xer.ca = ctx.r11.u32 > 11;
          ctx.r28.u64 = ctx.r11.u64 - 12;
          ctx.cr0.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
          if (!ctx.cr0.eq) {
            ctx.r30.u64 = buffer.state;
            Collect(ctx.r30.u64, 0x82BC76D4);
            ctx.r29.u64 = ctx.r31.u64 + 12;
            ctx.r23.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
            ctx.r5.u64 = ctx.r28.u64;
            ctx.r4.u64 = ctx.r29.u64;
            ctx.r3.u64 = ctx.r30.u64;
            Call(ComputeHash_8227BA30, 0x82BC76EC);
            const auto run = fable2_ui_string_push_run(
                base, ctx.r30.u32, ctx.r23.u32, ctx.r3.u32, ctx.r31.u32);
            ctx.r3.u64 = ctx.r31.u64;
            ctx.r11.u64 = run.previous_runs;
            ctx.r10.u64 = run.next_runs;
            Call(sub_82BC75D8, 0x82BC7718);
          }
        }
        const auto result = fable2_ui_string_buffer_write(base, ctx.r31.u32, ctx.r26.u32, remaining, 0);
        remaining -= result.written;
        ctx.r26.u64 += result.written;
        ctx.r27.u32 = remaining;
        ctx.r10.u64 = result.previous_cursor;
        ctx.r11.u64 = result.previous_cursor;
        ctx.r9.u64 = result.cursor;
        ctx.cr6.compare<uint32_t>(remaining, 0, ctx.xer);
      }
    }
    Leave(__restgprlr_23, 160);
  }

  void ReduceRuns() const {
    Enter(__savegprlr_27, 0x82BC75E0, 128);
    ctx.r28.u64 = ctx.r3.u64;
    auto buffer = fable2_ui_string_buffer_state(base, ctx.r28.u32);
    ctx.r11.u64 = buffer.runs;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r27.u64 = buffer.state;
      ctx.r4.s64 = -1;
      ctx.r31.u64 = 1;
      ctx.r3.u64 = ctx.r27.u64;
      Call(ProcessAndDispatchByType2_82BC5B30, 0x82BC7608);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r30.s64 = -2;
      do {
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r27.u64;
        Call(ProcessAndDispatchByType2_82BC5B30, 0x82BC761C);
        buffer = fable2_ui_string_buffer_state(base, ctx.r28.u32);
        ctx.r11.u64 = buffer.runs;
        ctx.r10.u64 = ctx.r11.u64 - ctx.r31.u64 + 1;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 10, ctx.xer);
        if (ctx.cr6.lt) ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r3.u32, ctx.xer);
        if (!fable2_ui_string_combine_runs(buffer.runs, ctx.r31.u32, ctx.r29.u32, ctx.r3.u32)) break;
        ++ctx.r31.u64;
        ctx.r29.u64 += ctx.r3.u64;
        --ctx.r30.u64;
        ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r27.u64;
      Call(sub_82BC6490, 0x82BC7658);
      ctx.r10.u64 = fable2_ui_string_record_merge(base, ctx.r28.u32, ctx.r31.u32);
      ctx.r11.u64 = ctx.r10.u64 - 1;
    }
    Leave(__restgprlr_27, 128);
  }

  void Join() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 2, ctx.xer);
    if (!ctx.cr6.lt) {
      Collect(ctx.r31.u64, 0x82BC64CC);
      const auto args = fable2_ui_script_argument_stack(base, ctx.r31.u32);
      ctx.r10.u64 = args.top;
      ctx.r9.u64 = args.delta;
      ctx.r11.s64 = args.count;
      ctx.xer.ca = args.carry;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.s64 = ctx.r11.s64 - 1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndDispatchElements2_822CE098, 0x82BC64EC);
      ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r8.u64 = ctx.r30.u32 << 3;
      ctx.r11.u64 = ctx.r7.u64 - ctx.r8.u64;
      ctx.r6.u64 = fable2_ui_string_merge_top(base, ctx.r31.u32, ctx.r30.u32);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = kEmptyStringBase;
        ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r5.u64 = 0;
        ctx.r4.s64 = kEmptyString;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ComputeHash_8227BA30, 0x82BC6524);
        const auto value = fable2_ui_string_push_run(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u32, 0);
        ctx.r10.u64 = 4;
        ctx.r11.u64 = value.previous_top;
        ctx.r9.u64 = value.next_top;
      }
    }
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)    \
  extern "C" REX_FUNC(symbol) {                       \
    if (fable2::functrace::enabled()) {               \
      __imp__##symbol(ctx, base);                     \
      return;                                        \
    }                                                \
    StringCall{{{ctx, base}}}.operation(__VA_ARGS__); \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiStringLibrary.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
