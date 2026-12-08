#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptWidget.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_21);
DECLARE_REX_FUNC(__restgprlr_21);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(ProcessAndGuardedDispatch_822C05F8);
DECLARE_REX_FUNC(ProcessAndComputeLengthAndProcess_82BA89B0);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ElementAccess_821E1498);
DECLARE_REX_FUNC(GetTypedField_822AF338);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);

namespace {

constexpr int64_t kWidgetLabels = -2112880640;
constexpr int64_t kMessageTable = -2093940736;

struct ScriptWidgetValue { uint32_t payload, kind; };
struct ScriptInteger { double number; int64_t integer; };
struct ScriptWidgetSize { double unadjusted, first, second; };
struct WidgetArgumentCall { uint32_t table, method; int64_t label; uint32_t publication_flags; };
struct ScriptMessageValue { uint32_t top, tag; };
struct ScriptCollector { uint32_t global_state, current, threshold; };
struct ScriptReset { uint32_t top, bottom; uint64_t next; bool cleared; };

extern "C" {
ScriptReset fable2_ui_clear_script_to_frame(uint8_t*, uint32_t);
WidgetArgumentCall fable2_ui_widget_argument_call(uint8_t*, uint32_t, bool);
ScriptMessageValue fable2_ui_script_message_value(uint8_t*, uint32_t);
uint32_t fable2_ui_script_message_payload(uint8_t*, uint32_t);
uint32_t fable2_ui_pop_script_message(uint8_t*, uint32_t);
ScriptCollector fable2_ui_script_collector(uint8_t*, uint32_t);
ScriptWidgetValue fable2_ui_push_typed_script_value(uint8_t*, uint32_t, uint32_t);
void fable2_ui_push_script_widget_number(uint8_t*, uint32_t, double);
void fable2_ui_push_script_widget_nil(uint8_t*, uint32_t);
ScriptInteger fable2_ui_script_integer(uint8_t*, uint32_t);
ScriptWidgetSize fable2_ui_script_widget_size(int32_t, int32_t, int32_t, int32_t);
}

struct ScriptWidget : fable2::ui::GuestFrame {
  uint32_t Local(uint32_t offset) const { return ctx.r1.u32 + offset; }
  uint32_t Load(uint32_t offset) const { return REX_LOAD_U32(Local(offset)); }
  void StoreLong(uint32_t offset, uint64_t value) const { REX_STORE_U64(Local(offset), value); }
  uint32_t Top() const { return REX_LOAD_U32(ctx.r31.u32 + 8); }
  void SetTop(uint32_t top) const { REX_STORE_U32(ctx.r31.u32 + 8, top); }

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

  void PublishWidgetArgument() const {
    Enter(__savegprlr_28, 0x82BB1838, 128);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r10.s64 = kWidgetLabels;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    const auto argument = fable2_ui_widget_argument_call(base, ctx.r3.u32, false);
    ctx.r28.s64 = argument.label;
    ctx.r11.u64 = argument.table;
    ctx.r9.u64 = argument.method;
    Invoke(0x82BB1868, ctx.r9.u64);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r28.u64;
    Call(ProcessAndApplyAndAccessElement_821E15A0, 0x82BB1878);
    ctx.r6.u64 = 0;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    const auto publication = fable2_ui_widget_argument_call(base, ctx.r3.u32, true);
    ctx.r5.u64 = publication.publication_flags;
    ctx.r8.u64 = publication.table;
    ctx.r7.u64 = publication.method;
    Invoke(0x82BB1898, ctx.r7.u64);
    Leave(__restgprlr_28, 128);
  }

  void ReadWidgetArgument() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = 1;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
    Call(ElementAccess_821E1498, 0x82BB1E7C);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.u64 = Top();
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    const auto value = fable2_ui_push_typed_script_value(base, ctx.r31.u32, ctx.r11.u32);
    ctx.r9.u64 = value.payload;
    ctx.r8.u64 = value.kind;
    ctx.r7.u64 = Top();
    ctx.r11.u64 = uint32_t(ctx.r7.u32 - 8);
    ctx.r7.u64 = ctx.r11.u64 + 8;
    Call(GetTypedField_822AF338, 0x82BB1EAC);
    ctx.r11.u64 = Top();
    ctx.r6.u64 = ctx.r11.u64 - 8;
    SetTop(ctx.r6.u32);
    LeaveInline(96, false);
  }

  void PushPosition() const {
    ctx.fpscr.disableFlushMode();
    const auto x = fable2_ui_script_integer(base, Local(96));
    const auto y = fable2_ui_script_integer(base, Local(100));
    ctx.f0.f64 = x.number;
    ctx.f13.s64 = x.integer;
    ctx.r4.u64 = uint32_t(x.integer);
    ctx.r11.s64 = ctx.r4.s32;
    ctx.f10.f64 = y.number;
    ctx.f12.u64 = ctx.r11.u64;
    ctx.f8.s64 = y.integer;
    ctx.r9.u64 = uint32_t(y.integer);
    ctx.r8.s64 = ctx.r9.s32;
    ctx.r5.u64 = Top();
    StoreLong(80, ctx.r8.u64);
    ctx.f7.u64 = ctx.r8.u64;
    ctx.f11.f64 = static_cast<double>(ctx.f12.s64);
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 2;
    ctx.f9.f64 = static_cast<float>(ctx.f11.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f9.f64);
    ctx.r11.u64 = Top();
    ctx.f6.f64 = static_cast<double>(ctx.f7.s64);
    ctx.f5.f64 = static_cast<float>(ctx.f6.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f5.f64);
    ctx.r7.u64 = ctx.r11.u64 + 8;
  }

  void CurrentWidgetPosition() const {
    EnterInline(288, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB2458);
    VCall(88, 0x82BB2468, ctx.r11, ctx.r10);
    VCall(60, 0x82BB2478, ctx.r9, ctx.r8);
    VCall(4, 0x82BB2488, ctx.r7, ctx.r6);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r5.u64 = 164;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BB2498);
    PushPosition();
    LeaveInline(288, false);
  }

  void PushWidgetSize(uint32_t mode) const {
    const bool raw_limits = mode >= 3;
    const uint32_t offset = mode == 1 ? 104 : 80;
    const uint32_t scratch = raw_limits ? 88 : 96;
    ctx.r10.u64 = Load(offset);
    ctx.r11.u64 = 3;
    ctx.r9.u64 = Top();
    ctx.r8.s64 = raw_limits ? 0 : kWidgetLabels;
    ctx.r7.s64 = ctx.r10.s32;
    if (raw_limits) ctx.r3.u64 = 3;
    else {
      ctx.r4.s64 = kWidgetLabels - (mode == 1 ? 11632 : 11624);
      ctx.r5.u64 = mode == 1 ? 5 : 4;
    }
    StoreLong(scratch, ctx.r7.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r7.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f12.f64);
    ctx.r6.u64 = Load(offset + 4);
    auto& second = raw_limits ? ctx.r5 : ctx.r9;
    second.s64 = ctx.r6.s32;
    StoreLong(scratch, second.u64);
    ctx.f11.u64 = second.u64;
    ctx.f10.f64 = static_cast<double>(ctx.f11.s64);
    ctx.r10.u64 = Top();
    ctx.f9.f64 = static_cast<float>(ctx.f10.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f9.f64);
    ctx.r11.u64 = Top();
    if (raw_limits) {
      fable2_ui_push_script_widget_nil(base, ctx.r31.u32);
      ctx.r4.u64 = ctx.r11.u64 + 8;
    } else {
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r8.u64 = ctx.r11.u64;
      ctx.r11.u64 = ctx.r10.u64;
      Call(InsertHashEntry_8219CDA8, 0x82BB2430);
    }
    ctx.r3.u64 = 3;
  }

  void PushScaledWidgetSize() const {
    ctx.r11.u64 = Load(84);
    ctx.r8.u64 = Load(80);
    const int32_t limit_x = ctx.r8.s32;
    const int32_t limit_y = ctx.r11.s32;
    ctx.r6.u64 = Load(104);
    ctx.r10.u64 = Load(108);
    ctx.fpscr.disableFlushMode();
    const auto result =
        fable2_ui_script_widget_size(limit_x, limit_y, ctx.r6.s32, ctx.r10.s32);
    ctx.f5.f64 = static_cast<float>(ctx.r10.s32);
    ctx.f6.f64 = static_cast<double>(limit_x);
    ctx.f7.f64 = static_cast<float>(ctx.r6.s32);
    StoreLong(88, static_cast<uint64_t>(int64_t(ctx.r6.s32)));
    ctx.f0.f64 = static_cast<float>(limit_x);
    ctx.cr6.compare(result.unadjusted, ctx.f0.f64);
    ctx.f13.f64 = result.first;
    ctx.f11.f64 = result.second;
    ctx.f0.s64 = FloatToInt(ctx.f13.f64);
    ctx.f12.s64 = FloatToInt(ctx.f11.f64);
    ctx.r9.u64 = Top();
    ctx.r11.u64 = 3;
    ctx.r6.s64 = kWidgetLabels;
    ctx.r5.u64 = 6;
    ctx.r4.s64 = kWidgetLabels - 11640;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.f13.s64 = ctx.f0.s32;
    ctx.r8.u64 = ctx.f12.u32;
    ctx.r7.s64 = ctx.r8.s32;
    ctx.f11.f64 = static_cast<double>(ctx.f13.s64);
    StoreLong(96, ctx.r7.u64);
    ctx.f10.u64 = ctx.r7.u64;
    ctx.f8.f64 = static_cast<float>(ctx.f11.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f8.f64);
    ctx.r10.u64 = Top();
    ctx.f9.f64 = static_cast<double>(ctx.f10.s64);
    ctx.f7.f64 = static_cast<float>(ctx.f9.f64);
    fable2_ui_push_script_widget_number(base, ctx.r31.u32, ctx.f7.f64);
    ctx.r11.u64 = Top();
    Call(InsertHashEntry_8219CDA8, 0x82BB2368);
    ctx.r3.u64 = 3;
  }

  static int64_t FloatToInt(double number) {
    if (std::isnan(number)) return 0x80000000;
    if (number >= INT_MAX) return INT_MAX;
    return simde_mm_cvttsd_si32(simde_mm_load_sd(&number));
  }

  void CurrentWidgetSize() const {
    Enter(__savegprlr_29, 0x82BB2168, 160);
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB2174);
    ctx.r30.u64 = ctx.r3.u64;
    VCall(88, 0x82BB2188, ctx.r11, ctx.r10);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 104;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 80);
    Invoke(0x82BB21A4, ctx.r8.u64);
    ctx.r3.u64 = ctx.r29.u64;
    VCall(56, 0x82BB21B8, ctx.r7, ctx.r6);
    ctx.r5.u64 = ctx.r1.u64 + 84;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    VCall(24, 0x82BB21D0, ctx.r11, ctx.r10);
    ctx.r11.u64 = Load(112);
    const uint32_t mode = ctx.r11.u32;
    ctx.cr6.compare<uint32_t>(mode, 1, ctx.xer);
    if (mode > 1) ctx.cr6.compare<uint32_t>(mode, 3, ctx.xer);
    if (mode == 2) PushScaledWidgetSize();
    else PushWidgetSize(mode);
    Leave(__restgprlr_29, 160);
  }

  void AppendReportValue() const {
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BB1FB0);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BB1FBC);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.u64 = Top();
    ctx.r9.s64 = -2101608448;
    REX_STORE_U32(Local(92), ctx.r27.u32);
    ctx.r7.u64 = 0;
    ctx.r4.s64 = ctx.r9.s64 + 24864;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    ctx.r3.u64 = ctx.r31.u64;
    const auto value = fable2_ui_push_typed_script_value(base, ctx.r31.u32, ctx.r11.u32);
    ctx.r8.u64 = value.payload;
    ctx.r6.u64 = value.kind;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r11.u64 = Top();
    ctx.r10.u64 = ctx.r11.u64 - 16;
    REX_STORE_U32(Local(88), ctx.r10.u32);
    ctx.r6.u64 = ctx.r10.u64 - ctx.r9.u64;
    Call(ProcessAndGuardedDispatch_822C05F8, 0x82BB200C);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r24.u64;
    } else {
      ctx.r11.u64 = Top();
      ctx.r4.u64 = ctx.r11.u64 - 8;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
      bool has_string = ctx.cr6.eq;
      if (!has_string) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB2038);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        has_string = !ctx.cr6.eq;
        if (has_string) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
          ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
          ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
          ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
          if (!ctx.cr6.lt) {
            ctx.r3.u64 = ctx.r31.u64;
            Call(ProcessLoopDispatch_8227B8B8, 0x82BB205C);
          }
          ctx.r11.u64 = Top();
          ctx.r4.u64 = ctx.r11.u64 - 8;
        }
      }
      if (has_string) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
        ctx.r4.u64 = ctx.r11.u64 + 16;
        ctx.xer.ca = ctx.r4.u32 < ctx.r11.u32;
        ctx.cr0.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
        has_string = !ctx.cr0.eq;
      }
      if (!has_string) ctx.r4.u64 = ctx.r25.u64;
    }
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BB2080);
  }

  void ReportScriptValues() const {
    Enter(__savegprlr_21, 0x82BB1ED8, 192);
    ctx.r23.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(Local(80), 0);
    ctx.r11.s64 = -2113929216;
    REX_STORE_U16(Local(84), 0);
    ctx.r5.s64 = -1;
    REX_STORE_U16(Local(86), 0);
    ctx.r22.s64 = ctx.r11.s64 + 3224;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r4.u64 = ctx.r22.u64;
    ctx.r9.u64 = Top();
    ctx.r8.u64 = ctx.r9.u64 - ctx.r10.u64;
    ctx.xer.ca = ctx.r8.s32 < 0 && (ctx.r8.u32 & 7) != 0;
    ctx.r28.s64 = ctx.r8.s32 >> 3;
    Call(StringInsert_82BA8850, 0x82BB1F18);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r4.u64 = 3;
    ctx.r21.u64 = 0;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
    Call(ElementAccess_821E1498, 0x82BB1F2C);
    ctx.r7.u64 = Top();
    const auto hook = fable2_ui_push_typed_script_value(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r6.u64 = hook.payload;
    ctx.r5.u64 = hook.kind;
    ctx.r11.u64 = REX_LOAD_U32(Top() - 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 7, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GetTypedField_822AF338, 0x82BB1F6C);
      ctx.r21.u64 = ctx.r3.u64;
    }
    ctx.r27.u64 = 1;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 1, ctx.xer);
    ctx.r30.u64 = 1;
    if (!ctx.cr6.lt) {
      ctx.r11.s64 = -2113929216;
      ctx.r10.s64 = ctx.r9.s64 = kWidgetLabels;
      ctx.r8.s64 = -2112946176;
      ctx.r26.s64 = ctx.r11.s64 + 3200;
      ctx.r25.s64 = kWidgetLabels - 11344;
      ctx.r24.s64 = kWidgetLabels - 11384;
      ctx.r29.s64 = ctx.r8.s64 + 7616;
      do {
        AppendReportValue();
        ++ctx.r30.u64;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r28.s32, ctx.xer);
        if (ctx.cr6.gt) break;
        ctx.r4.u64 = ctx.r26.u64;
        ctx.r5.s64 = -1;
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BB209C);
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r28.s32, ctx.xer);
      } while (!ctx.cr6.gt);
    }
    ctx.r30.u64 = Load(80);
    ctx.cr6.compare<uint32_t>(ctx.r21.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      ctx.r4.u64 = ctx.cr6.eq ? ctx.r22.u64 : ctx.r30.u64;
      ctx.r3.u64 = ctx.r21.u64;
      VCall(4, 0x82BB20D4, ctx.r11, ctx.r10);
    }
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.r4.u64 = ctx.cr6.eq ? ctx.r22.u64 : ctx.r30.u64;
    ctx.r11.s64 = kMessageTable;
    ctx.r3.u64 = 0;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    Invoke(0x82BB20F8, ctx.r10.u64);

    const auto reset = fable2_ui_clear_script_to_frame(base, ctx.r31.u32);
    ctx.r9.u64 = reset.top;
    ctx.r8.u64 = reset.bottom;
    if (reset.cleared) ctx.r10.u64 = reset.next;
    ctx.r11.u64 = reset.bottom;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(Local(86));
      ctx.r31.u64 = ctx.r11.u64 + 1;
      Call(GetSingleton_82BA8718, 0x82BB2148);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r31.u64;
      Call(ProcessIndexedRegion_82BA9068, 0x82BB2154);
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_21, 192);
  }

  void ReportScriptMessage() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto message = fable2_ui_script_message_value(base, ctx.r31.u32);
    ctx.r4.u64 = uint64_t(message.top) - 8;
    ctx.r11.u64 = message.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool has_string = ctx.cr6.eq;
    if (!has_string) {
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB29FC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_string = !ctx.cr6.eq;
      if (has_string) {
        const auto collector = fable2_ui_script_collector(base, ctx.r31.u32);
        ctx.r11.u64 = collector.global_state;
        ctx.r10.u64 = collector.current;
        ctx.r9.u64 = collector.threshold;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessLoopDispatch_8227B8B8, 0x82BB2A28);
        }
        ctx.r11.u64 = Top();
        ctx.r4.u64 = ctx.r11.u64 - 8;
      }
    }
    if (has_string) {
      ctx.r11.u64 = fable2_ui_script_message_payload(base, ctx.r4.u32);
      ctx.r4.u64 = ctx.r11.u64 + 16;
    } else {
      ctx.r4.u64 = 0;
    }
    ctx.r11.s64 = kMessageTable;
    ctx.r3.u64 = 2;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    Invoke(0x82BB2A4C, ctx.r10.u64);
    ctx.r11.u64 = fable2_ui_pop_script_message(base, ctx.r31.u32);
    ctx.r3.u64 = 0;
    ctx.r9.u64 = ctx.r11.u64 - 8;
    LeaveInline(96, false);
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
    ScriptWidget{{ctx, base}}.operation();   \
  }
#include "RustUiScriptWidget.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
