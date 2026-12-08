#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptApply.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_14);
DECLARE_REX_FUNC(__restgprlr_14);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(ProcessAndStoreElement_82BB1E58);
DECLARE_REX_FUNC(ProcessAndInitializeString_82BA8798);
DECLARE_REX_FUNC(ProcessAndComputeLengthAndProcess_82BA89B0);
DECLARE_REX_FUNC(ElementAccess_821E1498);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(ProcessAndAppendNode_82BC5CD8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(ProcessAndClearFields_82BA8800);
DECLARE_REX_FUNC(ProcessAndGuardedDispatch_822C05F8);
DECLARE_REX_FUNC(ProcessAndDispatchValue_82BC5C88);
DECLARE_REX_FUNC(GrowAndZeroBuffer_82BC55B8);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(ProcessApply_8227B7E0);
DECLARE_REX_FUNC(ProcessAndStoreElement2_821E1548);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess12_82BB5C30);
DECLARE_REX_FUNC(ProcessAndHashAndProcess6_82BB6820);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);

DECLARE_REX_FUNC(ProcessAndDispatchIndexedValue_822A5E98);
DECLARE_REX_FUNC(ProcessAndComputeAndDispatch_82BC7950);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess2_82BC77F0);

namespace {
constexpr int64_t kWidgetLabels = -2112880640;
constexpr int64_t kMessageTable = -2093940736;

struct ScriptValue { uint32_t payload, kind; };
struct ScriptReset { uint32_t top, bottom; uint64_t next; bool cleared; };
struct WidgetArgumentKind { uint32_t expected, kind; };

extern "C" {
ScriptValue fable2_ui_push_typed_script_value(uint8_t*, uint32_t, uint32_t);
ScriptReset fable2_ui_clear_script_to_frame(uint8_t*, uint32_t);
WidgetArgumentKind fable2_ui_widget_argument_kind(uint8_t*, uint32_t);
void fable2_ui_push_script_widget_number(uint8_t*, uint32_t, double);
void fable2_ui_push_script_widget_nil(uint8_t*, uint32_t);
void fable2_ui_push_script_widget_boolean(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_store_component(uint8_t*, uint32_t, uint32_t, double);
int64_t fable2_ui_script_color_integer(double);
uint64_t fable2_ui_measure_dispatch_text(uint8_t*, uint32_t);
uint64_t fable2_ui_push_script_widget_pointer(uint8_t*, uint32_t, uint32_t);
void fable2_ui_clear_widget_owner_name(uint8_t*, uint32_t, uint32_t);
}

struct ScriptApply : fable2::ui::GuestFrame {
  uint32_t Local(uint32_t offset) const { return ctx.r1.u32 + offset; }
  uint32_t Load(uint32_t offset) const { return REX_LOAD_U32(Local(offset)); }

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

  static int64_t FloatToInt(double number) {
    if (std::isnan(number)) return 0x80000000;
    if (number >= INT_MAX) return INT_MAX;
    return simde_mm_cvttsd_si32(simde_mm_load_sd(&number));
  }

  uint32_t State(const PPCRegister& owner) const { return REX_LOAD_U32(owner.u32 + 4); }
  uint32_t TopOf(const PPCRegister& script) const { return REX_LOAD_U32(script.u32 + 8); }

  void ScriptArgumentCount(const PPCRegister& script, PPCRegister& count, PPCRegister& top,
                           PPCRegister& bottom, PPCRegister& difference) const {
    top.u64 = TopOf(script);
    bottom.u64 = REX_LOAD_U32(script.u32 + 12);
    difference.u64 = top.u64 - bottom.u64;
    count.s64 = difference.s32 >> 3;
    ctx.xer.ca = difference.s32 < 0 && (difference.u32 & 7) != 0;
  }

  void RegisterApplyLabel(int64_t label, uint32_t length, uint32_t resume) const {
    ctx.r4.s64 = label;
    ctx.r5.u64 = length;
    ctx.r3.u64 = State(ctx.r31);
    Call(InsertHashEntry_8219CDA8, resume);
  }

  void StoreApplyArgument(int32_t index, uint32_t resume) const {
    ctx.r4.s64 = index;
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndDispatchIndexedValue_822A5E98, resume);
  }

  void ReportApplyFailure(uint32_t convert, uint32_t collect, uint32_t log, uint32_t clear) const {
    ctx.r30.u64 = State(ctx.r31);
    ctx.r11.u64 = TopOf(ctx.r30);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool has_string = ctx.cr6.eq;
    if (!has_string) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_string = !ctx.cr6.eq;
      if (has_string) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
        ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r30.u64;
          Call(ProcessLoopDispatch_8227B8B8, collect);
        }
        ctx.r11.u64 = TopOf(ctx.r30);
        ctx.r4.u64 = ctx.r11.u64 - 8;
      }
    }
    if (has_string) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
      ctx.r4.u64 = ctx.r11.u64 + 16;
    } else {
      ctx.r4.u64 = 0;
    }
    ctx.r11.s64 = kMessageTable;
    ctx.r3.u64 = 2;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    Invoke(log, ctx.r10.u64);

    ctx.r11.u64 = State(ctx.r31);
    const auto reset = fable2_ui_clear_script_to_frame(base, ctx.r11.u32);
    ctx.r9.u64 = reset.cleared ? reset.next : reset.bottom;
    ctx.r8.u64 = reset.top;
    if (reset.cleared) ctx.r7.u64 = reset.bottom;
    ctx.cr6.compare<uint32_t>(reset.top, reset.bottom, ctx.xer);
    ctx.r10.u64 = reset.bottom;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndClearFields_82BA8800, clear);
  }

  void PrepareApplyWidget() const {
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB1440);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r31.u64 + 8;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndInitializeString_82BA8798, 0x82BB1450);
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BB1460);
    ctx.r4.u64 = 2;
    ctx.r25.u64 = State(ctx.r31);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 16);
    ScriptArgumentCount(ctx.r25, ctx.r26, ctx.r10, ctx.r9, ctx.r8);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
    Call(ElementAccess_821E1498, 0x82BB1484);
    ctx.r11.s64 = -2113929216;
    ctx.r7.u64 = TopOf(ctx.r25);
    ctx.r28.s64 = -2093875200;
    ctx.r29.s64 = ctx.r11.s64 + 3488;
    const auto value = fable2_ui_push_typed_script_value(base, ctx.r25.u32, ctx.r3.u32);
    ctx.r6.u64 = value.payload;
    ctx.r3.u64 = value.kind;
    ctx.r11.u64 = TopOf(ctx.r25);
    RegisterApplyLabel(ctx.r29.s64, REX_LOAD_U32(ctx.r28.u32 - 10068), 0x82BB14C0);
    ctx.r5.u64 = ctx.r4.u64 = 0;
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndAppendNode_82BC5CD8, 0x82BB14D0);
    StoreApplyArgument(-10002, 0x82BB14DC);
  }

  void CommitWidgetApplication() const {
    RegisterApplyLabel(ctx.r29.s64, REX_LOAD_U32(ctx.r28.u32 - 10068), 0x82BB16D0);
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndDispatchValue_82BC5C88, 0x82BB16DC);
    ctx.r11.s64 = -2093875200;
    ctx.r10.s64 = kWidgetLabels;
    RegisterApplyLabel(kWidgetLabels - 11556, REX_LOAD_U32(ctx.r11.u32 - 10072), 0x82BB16F4);
    ctx.r8.u64 = State(ctx.r31);
    ctx.r9.u64 = 2;
    ctx.r7.u64 = TopOf(ctx.r8);
    ctx.r6.u64 = fable2_ui_push_script_widget_pointer(base, ctx.r8.u32, ctx.r30.u32);
    ctx.r11.u64 = ctx.r6.u64 - 8;
    StoreApplyArgument(-3, 0x82BB1720);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndCheckAndProcess2_82BC77F0, 0x82BB172C);
    const uint64_t label = ctx.r29.u64;
    ctx.r29.u64 = ctx.r3.u64;
    RegisterApplyLabel(label, REX_LOAD_U32(ctx.r28.u32 - 10068), 0x82BB1740);
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndDispatchValue_82BC5C88, 0x82BB174C);
    ctx.r5.s64 = -2093875200;
    RegisterApplyLabel(kWidgetLabels - 11572, REX_LOAD_U32(ctx.r5.u32 - 10064), 0x82BB1764);
    ctx.r3.s64 = ctx.r29.s32;
    ctx.r10.u64 = State(ctx.r31);
    ctx.r11.u64 = 3;
    REX_STORE_U64(Local(88), ctx.r3.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r3.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.r9.u64 = TopOf(ctx.r10);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    fable2_ui_push_script_widget_number(base, ctx.r10.u32, ctx.f12.f64);
    ctx.r8.u64 = TopOf(ctx.r10);
    ctx.r11.u64 = ctx.r8.u64 - 8;
    StoreApplyArgument(-3, 0x82BB17A4);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = State(ctx.r31);
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BB17B0);
    ctx.r3.u64 = ctx.r27.u64;
    VCall(32, 0x82BB17C4, ctx.r7, ctx.r6);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r30.u64;
    VCall(44, 0x82BB17E0, ctx.r11, ctx.r10);
    ctx.r6.u64 = 1;
    ctx.r5.u64 = 16;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    VCall(80, 0x82BB1800, ctx.r9, ctx.r8);
    ctx.r6.u64 = 1;
    ctx.r5.u64 = 32;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    VCall(80, 0x82BB1820, ctx.r7, ctx.r11);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndClearFields_82BA8800, 0x82BB1828);
  }

  void ApplyWidget() const {
    Enter(__savegprlr_25, 0x82BB1428, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    PrepareApplyWidget();
    ctx.r11.u64 = Load(80);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.s64 = -2113929216 + 3224;
    ctx.r4.u64 = ctx.r11.u64;
    ctx.r3.u64 = State(ctx.r31);
    Call(ProcessAndComputeAndDispatch_82BC7950, 0x82BB14FC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r25.u64 = 0;
    if (!ctx.cr6.eq) {
      ReportApplyFailure(0x82BB1528, 0x82BB1554, 0x82BB1578, 0x82BB15C0);
    } else {
      ctx.r3.u64 = State(ctx.r31);
      ctx.r11.s64 = -2101608448;
      REX_STORE_U32(Local(92), 0);
      ctx.r7.u64 = 0;
      ctx.r4.s64 = ctx.r11.s64 + 24864;
      ctx.r5.u64 = ctx.r1.u64 + 88;
      ctx.r11.u64 = TopOf(ctx.r3);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
      ctx.r11.u64 -= 8;
      REX_STORE_U32(Local(88), ctx.r11.u32);
      ctx.r6.u64 = ctx.r11.u64 - ctx.r10.u64;
      Call(ProcessAndGuardedDispatch_822C05F8, 0x82BB15F8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) CommitWidgetApplication();
      else ReportApplyFailure(0x82BB1620, 0x82BB164C, 0x82BB1670, 0x82BB16B8);
    }
    Leave(__restgprlr_25, 160);
  }

  void ReportMissingArgument() const {
    ctx.r19.u64 = 0;
    ctx.r11.s64 = kWidgetLabels;
    fable2_ui_clear_widget_owner_name(base, ctx.r1.u32, 96);
    ctx.r5.s64 = -1;
    ctx.r4.s64 = kWidgetLabels - 11460;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(StringInsert_82BA8850, 0x82BB1930);
    ctx.r10.s64 = -2092171264;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 - 7424);
    Call(ProcessAndProcessAndProcess1682_822844B0, 0x82BB1944);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.r11.s64 = -2113929216;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.r31.s64 = ctx.r11.s64 + 3224;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Load(88);
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.r4.u64 = ctx.r10.u32;
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BB197C);
    }
    ctx.r4.u64 = Load(96);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r4.u64 = ctx.r31.u64;
    ctx.r11.s64 = kMessageTable;
    ctx.r3.u64 = 1;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    Invoke(0x82BB19A0, ctx.r10.u64);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndClearFields_82BA8800, 0x82BB19A8);
  }

  void SetupDispatch() const {
    ctx.r15.u64 = 1;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r6.u64 = ctx.r1.u64 + 92;
    ctx.r18.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r17.u64 = 1;
    ctx.r5.u64 = ctx.r1.u64 + 84;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r27.u64;
    VCall(4, 0x82BB19E0, ctx.r11, ctx.r10);
    ctx.r3.u64 = State(ctx.r30);
    ctx.r9.s64 = -2101673984;
    ctx.r5.u64 = 0;
    ctx.r4.s64 = ctx.r9.s64 + 10704;
    ScriptArgumentCount(ctx.r3, ctx.r26, ctx.r8, ctx.r7, ctx.r6);
    REX_STORE_U32(Local(88), ctx.r26.u32);
    Call(ProcessApply_8227B7E0, 0x82BB1A08);
    ctx.r5.u64 = 2;
    ctx.r3.u64 = State(ctx.r30);
    ctx.r4.s64 = -10000;
    Call(ProcessAndStoreElement2_821E1548, 0x82BB1A18);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.s64 = -1;
    ctx.r3.u64 = State(ctx.r30);
    Call(ProcessAndStoreElement2_821E1548, 0x82BB1A28);
    ctx.r11.s64 = -2113929216;
    ctx.r16.s64 = ctx.r11.s64 + 3224;
    ctx.r11.u64 = Load(92);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r5.u64 = ctx.r16.u64;
    ctx.r4.s64 = -1;
    ctx.r3.u64 = State(ctx.r30);
    Call(ProcessAndHashString2_821E1408, 0x82BB1A54);
  }

  void ArgumentMethod(uint32_t resume, PPCRegister& table, PPCRegister& method) const {
    ctx.r6.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = ctx.r1.u64 + 84;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r27.u64;
    VCall(4, resume, table, method);
  }

  double ScriptFloat(uint32_t offset) const {
    ctx.fpscr.disableFlushMode();
    return std::bit_cast<float>(Load(offset));
  }

  void CopyDispatchVector() const {
    ctx.r3.u64 = State(ctx.r30);
    Call(ProcessAndDispatchAndProcess12_82BB5C30, 0x82BB1B84);
    ctx.r14.u64 = ctx.r3.u64;
    ++ctx.r31.u64;
    ctx.f0.f64 = ScriptFloat(80);
    fable2_ui_script_store_component(base, ctx.r14.u32, 0, ctx.f0.f64);
    ArgumentMethod(0x82BB1BB4, ctx.r11, ctx.r10);
    ++ctx.r31.u64;
    ctx.f13.f64 = ScriptFloat(80);
    fable2_ui_script_store_component(base, ctx.r14.u32, 4, ctx.f13.f64);
    ArgumentMethod(0x82BB1BE0, ctx.r9, ctx.r8);
    ctx.f12.f64 = ScriptFloat(80);
    fable2_ui_script_store_component(base, ctx.r14.u32, 8, ctx.f12.f64);
  }

  void CopyDispatchColor() const {
    ctx.r3.u64 = State(ctx.r30);
    Call(ProcessAndHashAndProcess6_82BB6820, 0x82BB1C50);
    ctx.r14.u64 = ctx.r3.u64;
    const std::array number{&ctx.f0, &ctx.f12, &ctx.f10, &ctx.f8};
    const std::array integer{&ctx.f13, &ctx.f11, &ctx.f9, &ctx.f7};
    const std::array byte{&ctx.r11, &ctx.r8, &ctx.r10, &ctx.r7};
    const std::array table{&ctx.r10, &ctx.r7, &ctx.r9};
    const std::array method{&ctx.r9, &ctx.r11, &ctx.r8};
    const std::array resume{0x82BB1C8Cu, 0x82BB1CC4u, 0x82BB1CFCu};
    for (size_t index = 0; index < number.size(); ++index) {
      number[index]->f64 = ScriptFloat(80);
      integer[index]->s64 = fable2_ui_script_color_integer(number[index]->f64);
      REX_STORE_U64(Local(96), integer[index]->u64);
      byte[index]->u64 = integer[index]->u8;
      REX_STORE_U8(ctx.r14.u32 + index, byte[index]->u8);
      if (index == resume.size()) break;
      ++ctx.r31.u64;
      ArgumentMethod(resume[index], *table[index], *method[index]);
    }
  }

  void PushDispatchNumber(bool integer) const {
    ctx.f0.f64 = ScriptFloat(80);
    ctx.r10.u64 = State(ctx.r30);
    if (integer) {
      ctx.f13.s64 = FloatToInt(ctx.f0.f64);
      REX_STORE_U64(Local(96), ctx.f13.u64);
      ctx.r9.u64 = ctx.f13.u32;
      ctx.r8.s64 = ctx.r9.s32;
      REX_STORE_U64(Local(104), ctx.r8.u64);
      ctx.f12.u64 = ctx.r8.u64;
      ctx.f11.f64 = static_cast<double>(ctx.f12.s64);
      ctx.r7.u64 = TopOf(ctx.r10);
      ctx.f10.f64 = static_cast<float>(ctx.f11.f64);
      fable2_ui_push_script_widget_number(base, ctx.r10.u32, ctx.f10.f64);
      ctx.r6.u64 = TopOf(ctx.r10);
      ctx.r11.u64 = ctx.r6.u64 - 8;
    } else {
      ctx.r9.u64 = TopOf(ctx.r10);
      fable2_ui_push_script_widget_number(base, ctx.r10.u32, ctx.f0.f64);
      ctx.r8.u64 = TopOf(ctx.r10);
      ctx.r11.u64 = ctx.r8.u64 - 8;
    }
  }

  void PushDispatchString() const {
    ctx.r11.u64 = Load(80);
    ctx.r4.u64 = ctx.r16.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r4.u64 = ctx.r10.u32;
    ctx.r3.u64 = State(ctx.r30);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = TopOf(ctx.r3);
      fable2_ui_push_script_widget_nil(base, ctx.r3.u32);
      ctx.r10.u64 = ctx.r11.u64 + 8;
    } else {
      const auto measured = fable2_ui_measure_dispatch_text(base, ctx.r4.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r11.u64 = measured;
      ctx.r5.u64 = measured;
      Call(InsertHashEntry_8219CDA8, 0x82BB1DBC);
    }
  }

  void PushDispatchArgument() const {
    ArgumentMethod(0x82BB1B3C, ctx.r11, ctx.r10);
    ctx.r11.u64 = Load(84);
    const auto type = fable2_ui_widget_argument_kind(base, ctx.r11.u32);
    ctx.r10.u64 = type.expected;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    switch (type.kind) {
      case 0: PushDispatchNumber(false); break;
      case 1: CopyDispatchVector(); break;
      case 2: PushDispatchNumber(true); break;
      case 3: CopyDispatchColor(); break;
      case 4: {
        ctx.r10.u64 = State(ctx.r30);
        ctx.r9.u64 = Load(80);
        ctx.r8.u64 = std::countl_zero(ctx.r9.u32);
        ctx.r7.u64 = TopOf(ctx.r10);
        ctx.r6.u64 = ctx.r8.u32 >> 5;
        ctx.r5.u64 = ctx.r6.u64 ^ 1;
        fable2_ui_push_script_widget_boolean(base, ctx.r10.u32, ctx.r5.u32);
        ctx.r4.u64 = TopOf(ctx.r10);
        ctx.r11.u64 = ctx.r4.u64 - 8;
        break;
      }
      case 5: PushDispatchString(); break;
      default:
        ctx.r11.u64 = REX_LOAD_U32(ctx.r20.u32 + 19068);
        ctx.r4.u64 = ctx.r21.u64;
        ctx.r3.u64 = 2;
        Invoke(0x82BB1DD4, ctx.r11.u64);
        break;
    }
  }

  void DispatchMatchedFunction() const {
    ctx.r11.s64 = -2093875200;
    ctx.r10.s64 = -2113929216;
    ctx.r4.s64 = ctx.r10.s64 + 3488;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 - 10068);
    Call(InsertHashEntry_8219CDA8, 0x82BB1A90);
    ctx.r9.u64 = State(ctx.r30);
    ctx.r4.s64 = -10002;
    ctx.r8.u64 = TopOf(ctx.r9);
    const auto qualifier =
        fable2_ui_push_typed_script_value(base, ctx.r9.u32, ctx.r8.u32 - 24);
    ctx.r7.u64 = qualifier.payload;
    ctx.r6.u64 = qualifier.kind;
    ctx.r5.u64 = TopOf(ctx.r9);
    ctx.r11.u64 = ctx.r5.u64 - 8;
    ctx.r3.u64 = State(ctx.r30);
    Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BB1AC0);

    ctx.r4.u64 = State(ctx.r30);
    ctx.r3.u64 = TopOf(ctx.r4);
    ctx.r31.u64 = ctx.r29.u64 + 1;
    ctx.r19.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r18.s32, ctx.xer);
    const auto callee = fable2_ui_push_typed_script_value(base, ctx.r4.u32, ctx.r3.u32 - 16);
    ctx.r10.u64 = callee.kind;
    ctx.r9.u64 = TopOf(ctx.r4);
    ctx.r11.u64 = ctx.r9.u64 - 8;
    if (!ctx.cr6.gt) {
      ctx.r11.s64 = kWidgetLabels;
      ctx.r20.s64 = kMessageTable;
      ctx.r28.u64 = 3;
      ctx.r26.s64 = ctx.r25.s64 = ctx.r24.s64 = ctx.r23.s64 = ctx.r22.s64 =
          ctx.r29.s64 = -2092171264;
      ctx.r21.s64 = kWidgetLabels - 11424;
      do {
        PushDispatchArgument();
        ++ctx.r31.u64;
        ++ctx.r17.u64;
        ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r18.s32, ctx.xer);
      } while (!ctx.cr6.gt);
      ctx.r26.u64 = Load(88);
    }
    ctx.r31.u64 = State(ctx.r30);
    ctx.r4.u64 = ctx.r26.u64 + 1;
    ctx.xer.ca = ctx.r4.u32 < ctx.r26.u32;
    ctx.cr0.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(GetIndexedPointer_82BC5448, 0x82BB1E04);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
      ctx.r7.u64 = ctx.r3.u64 - ctx.r11.u64;
    } else {
      ctx.r7.u64 = 0;
    }
    ctx.r11.u64 = ctx.r17.u64 + 1;
    ctx.r10.u64 = TopOf(ctx.r31);
    REX_STORE_U32(Local(100), 0);
    ctx.r9.s64 = -2101608448;
    ctx.r8.u64 = uint32_t(ctx.r11.u32 * 8);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r11.u64 = ctx.r10.u64 - ctx.r8.u64;
    ctx.r4.s64 = ctx.r9.s64 + 24864;
    REX_STORE_U32(Local(96), ctx.r11.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = ctx.r11.u64 - ctx.r6.u64;
    Call(ProcessAndGuardedDispatch_822C05F8, 0x82BB1E40);
  }

  void DispatchWidget() const {
    Enter(__savegprlr_14, 0x82BB18A8, 272);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r3.u64 = State(ctx.r30);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB18C0);
    ctx.r28.u64 = ctx.r3.u64;
    VCall(52, 0x82BB18D4, ctx.r11, ctx.r10);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r28.u64;
    VCall(32, 0x82BB18EC, ctx.r9, ctx.r8);
    ctx.r4.u64 = ctx.r29.u64;
    VCall(40, 0x82BB1900, ctx.r7, ctx.r6);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 1, ctx.xer);
    if (ctx.cr6.lt) {
      ReportMissingArgument();
    } else {
      SetupDispatch();
      ctx.r3.u64 = State(ctx.r30);
      ctx.r11.s64 = -2113339392;
      ctx.r10.s64 = ctx.r11.s64 + 1876;
      ctx.r11.u64 = uint64_t(TopOf(ctx.r3)) - 8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
        if (ctx.cr6.eq) DispatchMatchedFunction();
      }
      ctx.r4.u64 = ctx.r26.u64;
      ctx.r3.u64 = State(ctx.r30);
      Call(GrowAndZeroBuffer_82BC55B8, 0x82BB1E4C);
    }
    Leave(__restgprlr_14, 272);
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
    ScriptApply{{ctx, base}}.operation();    \
  }
#include "RustUiScriptApply.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
