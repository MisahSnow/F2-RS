#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiWidgetSearch.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(GetTypedField_822AF338);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(ProcessAndGetPointerAndProcess_821885C0);
DECLARE_REX_FUNC(ProcessAndAppendNode_82BC5CD8);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(ProcessDispatchLoop_8229A518);

namespace {
constexpr int64_t kScriptNames = -2112880640;
constexpr int64_t kScriptSentinel = -2113339392;

struct WidgetSearchArgument { uint64_t value; uint32_t bottom, top; };
struct WidgetSearchString { uint32_t raw; uint64_t data; };
struct ScriptReset { uint32_t top, bottom; uint64_t next; bool cleared; };

extern "C" {
WidgetSearchArgument fable2_ui_widget_search_argument(uint8_t*, uint32_t, uint32_t);
WidgetSearchString fable2_ui_widget_search_string(uint8_t*, uint32_t);
ScriptReset fable2_ui_clear_script_to_frame(uint8_t*, uint32_t);
void fable2_ui_push_script_widget_nil(uint8_t*, uint32_t);
void fable2_ui_push_script_widget_number(uint8_t*, uint32_t, double);
uint64_t fable2_ui_measure_dispatch_text(uint8_t*, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
}

struct WidgetSearch : fable2::ui::GuestFrame {
  uint32_t Top() const { return REX_LOAD_U32(ctx.r31.u32 + 8); }

  void Invoke(uint32_t return_address, uint64_t method) const {
    ctx.ctr.u64 = method;
    ctx.lr = return_address;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void VCall(uint32_t slot, uint32_t resume, PPCRegister& table, PPCRegister& method) const {
    table.u64 = REX_LOAD_U32(ctx.r3.u32);
    method.u64 = REX_LOAD_U32(table.u32 + slot);
    Invoke(resume, method.u64);
  }

  void SelectStringArgument(uint32_t offset, uint64_t sentinel, bool refreshed = false) const {
    const auto argument = fable2_ui_widget_search_argument(base, ctx.r31.u32, offset);
    if (offset != 0) ctx.r11.u64 = argument.bottom;
    if (offset == 0 && refreshed) ctx.r11.u64 = argument.top;
    else ctx.r10.u64 = argument.top;
    ctx.r4.u64 = argument.value;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, argument.top, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.u64 = sentinel;
  }

  bool ConvertStringArgument(uint32_t offset, uint64_t sentinel, PPCRegister& output,
                             uint32_t convert, uint32_t collect) const {
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        output.u64 = 0;
        return false;
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessLoopDispatch_8227B8B8, collect);
      }
      SelectStringArgument(offset, sentinel, true);
    }
    const auto value = fable2_ui_widget_search_string(base, ctx.r4.u32);
    ctx.r11.u64 = value.raw;
    output.u64 = value.data;
    ctx.xer.ca = output.u32 < ctx.r11.u32;
    ctx.cr0.compare<int32_t>(output.s32, 0, ctx.xer);
    return !ctx.cr0.eq;
  }

  void ReportStringArgument(uint32_t argument, uint32_t resume, uint32_t type_names) const {
    ctx.r4.u64 = argument;
    ctx.r5.u64 = REX_LOAD_U32(type_names + 16);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC68F0, resume);
  }

  void RequireStringArgument(uint32_t offset, PPCRegister& output,
                             uint32_t convert, uint32_t collect, uint32_t error) const {
    SelectStringArgument(offset, ctx.r25.u64);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ConvertStringArgument(offset, ctx.r25.u64, output, convert, collect)) {
      ReportStringArgument(offset / 8 + 1, error, ctx.r24.u32);
    }
  }

  void GetScriptReceiver(uint32_t hash, uint32_t lookup) const {
    ctx.r11.s64 = kScriptNames;
    ctx.r4.s64 = -10002;
    ctx.r5.s64 = kScriptNames - 6624;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, hash);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetTypedField_822AF338, lookup);
  }

  void UseSelection(uint32_t slot, uint32_t resume) const {
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r26.u64;
    VCall(slot, resume, ctx.r11, ctx.r10);
  }

  bool ResolveSelection(PPCRegister& result, uint32_t slot, uint32_t resume) const {
    UseSelection(slot, resume);
    result.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(result.s32, -1, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReadScriptNumber(uint32_t argument, uint32_t resume) const {
    ctx.r4.u64 = argument;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndGetPointerAndProcess_821885C0, resume);
  }

  bool SelectReplacementValue() const {
    UseSelection(12, 0x82BC0838);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ReadScriptNumber(3, 0x82BC084C);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32);
      ctx.r11.s64 = -2113273856;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r26.u64;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
      ctx.fpscr.disableFlushMode();
      ctx.f2.f64 = std::bit_cast<float>(REX_LOAD_U32(ctx.r11.u32 - 2932));
      Invoke(0x82BC0870, ctx.r9.u64);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
      if (!ctx.cr6.eq) return false;
      RequireStringArgument(16, ctx.r30, 0x82BC08A8, 0x82BC08D4, 0x82BC0908);
      ctx.r6.u64 = ctx.r30.u64;
      UseSelection(28, 0x82BC0928);
    }
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, -1, ctx.xer);
    return !ctx.cr6.eq;
  }

  void WriteReplacementValue() const {
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r26.u64;
    VCall(12, 0x82BC0950, ctx.r11, ctx.r10);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ReadScriptNumber(5, 0x82BC0964);
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r26.u64;
      VCall(48, 0x82BC0984, ctx.r11, ctx.r10);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
      if (!ctx.cr6.eq) return;
      RequireStringArgument(32, ctx.r30, 0x82BC09BC, 0x82BC09E8, 0x82BC0A1C);
      ctx.r7.u64 = ctx.r30.u64;
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r26.u64;
      VCall(44, 0x82BC0A40, ctx.r11, ctx.r10);
    }
  }

  void ReturnNil() const {
    ctx.r11.u64 = Top();
    ctx.r3.u64 = 1;
    fable2_ui_push_script_widget_nil(base, ctx.r31.u32);
    ctx.r10.u64 = ctx.r11.u64 + 8;
  }

  void UpdateNamedWidgetValues() const {
    Enter(__savegprlr_23, 0x82BC05D0, 160);
    ctx.r31.u64 = ctx.r3.u64;
    GetScriptReceiver(0x82BC05E8, 0x82BC05F4);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r25.s64 = kScriptSentinel + 1876;
    SelectStringArgument(0, ctx.r25.u64);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    ctx.r11.s64 = kScriptSentinel;
    ctx.r23.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    ctx.r24.s64 = kScriptSentinel + 1744;
    if (!ConvertStringArgument(0, ctx.r25.u64, ctx.r28, 0x82BC0634, 0x82BC0660)) {
      ReportStringArgument(1, 0x82BC0690, ctx.r24.u32);
    }
    RequireStringArgument(8, ctx.r29, 0x82BC06BC, 0x82BC06E8, 0x82BC071C);
    RequireStringArgument(24, ctx.r30, 0x82BC0748, 0x82BC0774, 0x82BC07A8);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r26.u64;
    VCall(20, 0x82BC07C0, ctx.r11, ctx.r10);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, -1, ctx.xer);
    if (!ctx.cr6.eq && ResolveSelection(ctx.r29, 24, 0x82BC07E8)) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r26.u64;
      VCall(24, 0x82BC0810, ctx.r11, ctx.r10);
      ctx.r27.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, -1, ctx.xer);
      if (!ctx.cr6.eq && SelectReplacementValue()) WriteReplacementValue();
    }
    ReturnNil();
    Leave(__restgprlr_23, 160);
  }

  void PushMemberName() const {
    ctx.r4.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = Top();
      fable2_ui_push_script_widget_nil(base, ctx.r31.u32);
      ctx.r10.u64 = ctx.r11.u64 + 8;
      return;
    }
    ctx.r11.u64 = fable2_ui_measure_dispatch_text(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(InsertHashEntry_8219CDA8, 0x82BC0C74);
  }

  void AppendNamedMember() const {
    ctx.r30.u64 = ctx.r5.u64 + 1;
    ctx.r11.u64 = Top();
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r10.s64 = ctx.r30.s32;
    ctx.r3.u64 = ctx.r29.u64;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r10.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f12.f64);
    ctx.r9.u64 = ctx.r11.u64 + 8;
    VCall(16, 0x82BC0C28, ctx.r8, ctx.r7);
    PushMemberName();
    const auto table = fable2_ui_widget_search_argument(base, ctx.r31.u32, 0);
    ctx.r4.u64 = table.value;
    ctx.r11.u64 = table.top;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r24.u64;
    ctx.r6.u64 = ctx.r11.u64 - 8;
    ctx.r5.u64 = ctx.r11.u64 - 16;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessDispatchLoop_8229A518, 0x82BC0C98);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r28.s32, ctx.xer);
  }

  void ListNamedWidgetValues() const {
    Enter(__savegprlr_24, 0x82BC0A68, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptSentinel;
    ctx.r24.s64 = ctx.r11.s64 + 1876;
    SelectStringArgument(0, ctx.r24.u64);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    ctx.r25.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ConvertStringArgument(0, ctx.r24.u64, ctx.r30, 0x82BC0AA4, 0x82BC0AD0)) {
      ctx.r11.s64 = kScriptSentinel;
      ctx.r10.s64 = ctx.r11.s64 + 1744;
      ReportStringArgument(1, 0x82BC0B08, ctx.r10.u32);
    }
    GetScriptReceiver(0x82BC0B1C, 0x82BC0B28);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    VCall(20, 0x82BC0B40, ctx.r10, ctx.r9);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r11.u64 = Top();
    ctx.cr6.compare<int32_t>(ctx.r27.s32, -1, ctx.xer);
    if (ctx.cr6.eq) {
      ReturnNil();
    } else {
      const auto reset = fable2_ui_clear_script_to_frame(base, ctx.r31.u32);
      ctx.r10.u64 = reset.bottom;
      if (reset.cleared) {
        ctx.r9.u64 = reset.top;
        ctx.r8.u64 = reset.bottom;
        ctx.r10.u64 = reset.next;
      }
      ctx.cr6.compare<uint32_t>(reset.top, reset.bottom, ctx.xer);
      ctx.r11.u64 = reset.bottom;
      ctx.r5.u64 = ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndAppendNode_82BC5CD8, 0x82BC0BB4);
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = ctx.r29.u64;
      VCall(8, 0x82BC0BCC, ctx.r10, ctx.r9);
      ctx.r28.u64 = ctx.r3.u64;
      ctx.r5.u64 = 0;
      ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r26.u64 = 3;
        do {
          AppendNamedMember();
        } while (ctx.cr6.lt);
      }
      ctx.r3.u64 = 1;
    }
    Leave(__restgprlr_24, 160);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation) \
  extern "C" REX_FUNC(symbol) {              \
    if (fable2::functrace::enabled()) {        \
      __imp__##symbol(ctx, base);             \
      return;                                \
    }                                        \
    WidgetSearch{{ctx, base}}.operation();    \
  }
#include "RustUiWidgetSearch.inc"
#undef UI_ENTRY

#endif
