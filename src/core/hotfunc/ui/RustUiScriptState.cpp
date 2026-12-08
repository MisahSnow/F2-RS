#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"

DECLARE_REX_FUNC(StateDispatch_82BCBB40);
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptState.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(ProcessAndIterateAndProcess_82A2B3C0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess342_82BC5C08);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(StateDispatch_82BCA7D8);
DECLARE_REX_FUNC(sub_82BC9860);
DECLARE_REX_FUNC(ProcessAndGuardedDispatch_822C05F8);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);

DECLARE_REX_FUNC(ProcessAndComputeAndProcess26_82BC8CB8);

DECLARE_REX_FUNC(ProcessAndDispatchState_82BCB7E8);

namespace {
struct ScriptEnvironmentWrite { uint32_t frame, closure_slot, closure; };
struct ScriptValue { uint32_t payload, kind; };
struct ScriptErrorName { uint64_t left, right; uint32_t expected_byte; int64_t difference; };
struct ScriptCollectorOption { uint32_t previous, threshold; };
struct ScriptDebugLocation { uint64_t source; uint32_t line; bool has_line; };

extern "C" {
ScriptErrorName fable2_ui_compare_script_error_name(uint8_t*, uint64_t, uint64_t);
uint32_t fable2_ui_script_error_frame_distance(uint32_t, uint32_t);
ScriptDebugLocation fable2_ui_script_debug_location(uint8_t*, uint64_t);
ScriptEnvironmentWrite fable2_ui_set_script_environment(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_recolor_script_environment(uint8_t*, uint32_t, uint8_t, uint8_t);
ScriptValue fable2_ui_copy_script_value(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
void fable2_ui_prepare_protected_script_call(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_finish_protected_script_call(uint8_t*, uint32_t, uint32_t);
ScriptCollectorOption fable2_ui_update_script_collector_option(uint8_t*, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_start_script_collector(uint8_t*, uint32_t);
}

struct ScriptState : fable2::ui::GuestFrame {
  uint32_t Top() const { return REX_LOAD_U32(ctx.r31.u32 + 8); }
  uint32_t Local(uint32_t offset) const { return ctx.r1.u32 + offset; }

  void Invoke(uint32_t resume, uint64_t function) const {
    ctx.ctr.u64 = function;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void RecolorEnvironment() const {
    ctx.r11.u64 = Top();
    ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 4, ctx.xer);
    if (ctx.cr6.lt) return;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 - 8);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 5);
    ctx.r9.u64 = ctx.r11.u32 & 3;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r10.u32 + 5);
    ctx.r9.u64 = ctx.r11.u32 & 4;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r9.u64 = REX_LOAD_U8(ctx.r3.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 1, ctx.xer);
    if (ctx.cr6.eq) {
      Call(StateDispatch_82BCA7D8, 0x82BC5830);
    } else {
      const uint32_t white = REX_LOAD_U8(ctx.r3.u32 + 20);
      ctx.r9.u64 = (ctx.r11.u32 & 0xf8) | (white & 7);
      ctx.r8.u64 = (uint64_t(ctx.r9.u8) << 32) |
                    fable2_ui_recolor_script_environment(base, ctx.r10.u32, ctx.r11.u8, white);
    }
  }

  void RecolorUpvalue() const {
    ctx.r11.u64 = Top();
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    if (ctx.cr6.lt) return;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 - 8);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 5);
    ctx.r10.u64 = ctx.r11.u32 & 3;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32);
    ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 5);
    ctx.r8.u64 = ctx.r9.u32 & 4;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 1, ctx.xer);
    if (ctx.cr6.eq) {
      Call(StateDispatch_82BCA7D8, 0x82BC5830);
    } else {
      const uint32_t white = REX_LOAD_U8(ctx.r3.u32 + 20);
      ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 5);
      ctx.r10.u64 = (ctx.r9.u32 & 0xf8) | (white & 7);
      ctx.r8.u64 = (uint64_t(ctx.r10.u8) << 32) |
                    fable2_ui_recolor_script_environment(base, ctx.r11.u32, ctx.r9.u8, white);
    }
  }

  void AssignScriptSlot() const {
    EnterInline(128, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, -10001, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = -2112946176;
        ctx.r4.s64 = ctx.r11.s64 + 7912;
        Call(sub_82BC9860, 0x82BC5738);
      }
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5744);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, -10001, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r8.u64 = REX_LOAD_U32(Top() - 8);
      const auto written = fable2_ui_set_script_environment(base, ctx.r31.u32, ctx.r8.u32);
      ctx.r9.u64 = written.closure_slot;
      ctx.r10.u64 = written.closure;
      RecolorEnvironment();
    } else {
      ctx.r11.u64 = Top();
      ctx.cr6.compare<int32_t>(ctx.r30.s32, -10002, ctx.xer);
      const auto copied = fable2_ui_copy_script_value(base, ctx.r3.u32, ctx.r11.u32 - 8);
      ctx.r10.u64 = copied.payload;
      ctx.r9.u64 = copied.kind;
      if (ctx.cr6.lt) RecolorUpvalue();
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    LeaveInline(128, true);
  }

  void ProtectedDispatch() const {
    Enter(__savegprlr_29, 0x82BC6138, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2112946176;
      ctx.r6.s64 = ctx.r11.s64 + 7948;
    }
    const uint32_t stack = ctx.r1.u32;
    fable2_ui_prepare_protected_script_call(
        base, stack, ctx.r31.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32);
    ctx.r11.u64 = 0;
    ctx.r10.u64 = ctx.r1.u64 + 112;
    ctx.r9.s64 = -2101542912;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.s64 = ctx.r9.s64 - 11168;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = Top();
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
    ctx.r6.u64 = ctx.r8.u64 - ctx.r6.u64;
    Call(ProcessAndGuardedDispatch_822C05F8, 0x82BC61A0);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r5.u64 = REX_LOAD_U32(Local(92));
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = REX_LOAD_U32(Local(84));
    ctx.r6.u64 = 0;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    Invoke(0x82BC61C8, ctx.r11.u64);
    ctx.r10.u64 = fable2_ui_finish_protected_script_call(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r9.u64 = ctx.r10.u64 - ctx.r29.u64;
    Leave(__restgprlr_29, 176);
  }

  void ReportScriptArgumentError() const {
    constexpr int64_t strings = -2112946176;
    Enter(__savegprlr_29, 0x82BC67F8, 272);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.s64 = strings;
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r4.s64 = strings + 7952;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BC68B0);
      Leave(__restgprlr_29, 272);
      return;
    }

    ctx.r9.u64 = fable2_ui_script_error_frame_distance(ctx.r11.u32, ctx.r10.u32);
    ctx.r10.u64 = 24;
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r11.s64 = strings;
    REX_STORE_U32(Local(224), ctx.r9.u32);
    ctx.r4.s64 = strings + 7976;
    Call(ProcessAndComputeAndProcess26_82BC8CB8, 0x82BC6838);
    ctx.r10.s64 = strings + 7980;
    ctx.r11.u64 = REX_LOAD_U32(Local(136));
    const auto name = fable2_ui_compare_script_error_name(base, ctx.r11.u64, ctx.r10.u64);
    ctx.r11.u64 = name.left;
    ctx.r10.u64 = name.right;
    ctx.r8.u64 = name.expected_byte;
    ctx.r9.s64 = name.difference;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    bool first_parameter = false;
    if (ctx.cr6.eq) {
      ctx.xer.ca = ctx.r30.u32 != 0;
      --ctx.r30.u64;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      first_parameter = ctx.cr0.eq;
    }
    if (first_parameter) {
      ctx.r11.s64 = strings;
      ctx.r5.u64 = REX_LOAD_U32(Local(132));
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r4.s64 = strings + 7988;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BC6890);
    } else {
      ctx.r6.u64 = REX_LOAD_U32(Local(132));
      ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = strings;
        ctx.r6.s64 = strings + 7948;
        REX_STORE_U32(Local(132), ctx.r6.u32);
      }
      ctx.r11.s64 = strings;
      ctx.r7.u64 = ctx.r29.u64;
      ctx.r4.s64 = strings + 8020;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BC68E8);
    }
    Leave(__restgprlr_29, 272);
  }

  void PushScriptLocation() const {
    EnterInline(240, false);
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndIterateAndProcess_82A2B3C0, 0x82BC699C);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2113208320;
      ctx.r5.u64 = ctx.r1.u64 + 112;
      ctx.r4.s64 = ctx.r11.s64 + 2224;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndComputeAndProcess26_82BC8CB8, 0x82BC69B8);
      const auto location = fable2_ui_script_debug_location(base, ctx.r1.u64 + 112);
      ctx.r6.u64 = location.line;
      ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      if (location.has_line) {
        ctx.r11.s64 = -2112946176;
        ctx.r5.u64 = location.source;
        ctx.r4.s64 = ctx.r11.s64 + 8072;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BC69D8);
        LeaveInline(240, false);
        return;
      }
    }
    ctx.r11.s64 = -2113929216;
    ctx.r5.u64 = 0;
    ctx.r4.s64 = ctx.r11.s64 + 3224;
    ctx.r3.u64 = ctx.r31.u64;
    Call(InsertHashEntry_8219CDA8, 0x82BC6A00);
    LeaveInline(240, false);
  }

  void ForceCollection() const {
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 1, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.u64 = 0;
      ctx.r10.u64 = fable2_ui_start_script_collector(base, ctx.r31.u32);
      ctx.r9.u64 = 2;
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(StateDispatch_82BCBB40, 0x82BC6378);
      ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    }
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndDispatchState_82BCB7E8, 0x82BC638C);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(StateDispatch_82BCBB40, 0x82BC63A0);
      ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
    ctx.r10.u64 = 100;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
    ctx.r8.u64 = ctx.r11.u32 / ctx.r10.u32;
    ctx.r7.s64 = static_cast<int32_t>(ctx.r8.u32 * ctx.r9.u32);
    REX_STORE_U32(ctx.r31.u32 + 64, ctx.r7.u32);
  }

  void StepCollection() const {
    const auto option =
        fable2_ui_update_script_collector_option(base, ctx.r31.u32, 5, ctx.r4.u32);
    ctx.r11.u64 = option.previous;
    ctx.cr6.compare<uint32_t>(uint32_t(ctx.r4.u32 * 1024), ctx.r11.u32, ctx.xer);
    ctx.r10.u64 = option.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    do {
      if (ctx.cr6.gt) break;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessLoopDispatch_8227B8B8, 0x82BC6428);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    } while (!ctx.cr6.gt);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r29.u64 = 1;
  }

  void CollectorControl() const {
    Enter(__savegprlr_29, 0x82BC62C0, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r6.u64;
    ctx.r12.s64 = -2101608448 + 25320;
    ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + uint32_t(ctx.r7.u32 * 4));
    ctx.ctr.u64 = ctx.r0.u64;
    switch (ctx.r7.u32) {
      case 2: ForceCollection(); break;
      case 5: StepCollection(); break;
      case 0: case 1: case 3: case 4: case 6: case 7: {
        const uint32_t operation = ctx.r7.u32;
        const auto result =
            fable2_ui_update_script_collector_option(base, ctx.r31.u32, operation, ctx.r4.u32);
        switch (operation) {
          case 0: ctx.r11.s64 = -3; break;
          case 1: ctx.r11.u64 = result.previous; break;
          case 3: case 4:
            ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
            ctx.r29.u64 = result.previous;
            break;
          case 6: case 7: ctx.r29.u64 = result.previous; break;
        }
        break;
      }
      default: __builtin_trap();
    }
    ctx.r3.u64 = ctx.r29.u64;
    Leave(__restgprlr_29, 112);
  }
};

}  // namespace

#define UI_CALLEE(...)
#define UI_ENTRY(address, symbol, operation) \
  extern "C" REX_FUNC(symbol) {              \
    if (fable2::functrace::enabled()) {        \
      __imp__##symbol(ctx, base);             \
      return;                                \
    }                                        \
    ScriptState{{ctx, base}}.operation();    \
  }
#include "RustUiScriptState.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
