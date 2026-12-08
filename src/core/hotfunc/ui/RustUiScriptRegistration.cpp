#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptRegistration.inc"
#undef UI_CALLEE
#undef UI_ENTRY

extern "C" void fable2_gui_note_script_registration(PPCContext&, uint8_t*, uint32_t);

DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess27_82BC62B8);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(ProcessApply_8227B7E0);
DECLARE_REX_FUNC(ComputeStringHash_82BC5EB0);
DECLARE_REX_FUNC(ProcessAndStoreIndexedValue_82BC5F48);
DECLARE_REX_FUNC(ProcessAndAppendNode_82BC5CD8);
DECLARE_REX_FUNC(ProcessAndInitializeAndProcess3_82BBB1C8);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(DispatchValue_821CF230);
DECLARE_REX_FUNC(GetTimebase_8221EB58);
DECLARE_REX_FUNC(ProcessAndGuardedDispatch_822C05F8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess46_82BAA238);
DECLARE_REX_FUNC(ProcessAndCompareAndProcess_82BA8AC8);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(StringInsert_82BA8850);

DECLARE_REX_FUNC(ProcessAndSerializeAndProcess2_82BB2CB8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess57_82BBA1D8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess58_82BBB3A8);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess55_82BB46A8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess56_82BB5C90);

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndSetjmp_822C0568);
DECLARE_REX_FUNC(sub_82BC7D80);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(ComputeHash_8227BA30);
DECLARE_REX_FUNC(IncrementAndCheckThreshold_8219EE00);
namespace {
constexpr int64_t kScriptLabelPage = -2112880640;
constexpr int64_t kRegistryPage = -2093940736;

struct WidgetScriptRegistration { uint32_t bytecode, name; };
struct ScriptTiming { uint64_t product, ratio; };
struct ScriptReset { uint32_t top, bottom; uint64_t next; bool cleared; };
struct ScriptValue { uint32_t payload, kind; };

extern "C" {
WidgetScriptRegistration fable2_ui_widget_script_registration(size_t);
ScriptTiming fable2_ui_script_timer_ratio(uint64_t, int64_t);
void fable2_ui_initialize_allocated_script_state(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_measure_pool_string(uint8_t*, uint32_t);
void fable2_ui_write_script_value(uint8_t*, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
void fable2_ui_init_script_owner(uint8_t*, uint32_t, uint32_t);
void fable2_ui_clear_widget_owner_name(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_push_script_widget_pointer(uint8_t*, uint32_t, uint32_t);
void fable2_ui_push_script_widget_number(uint8_t*, uint32_t, double);
ScriptValue fable2_ui_copy_script_value(uint8_t*, uint32_t, uint32_t);
ScriptReset fable2_ui_clear_script_to_frame(uint8_t*, uint32_t);
}

struct ScriptRegistration : fable2::ui::GuestFrame {
  uint32_t Local(uint32_t offset) const { return ctx.r1.u32 + offset; }
  uint32_t OwnerState() const { return REX_LOAD_U32(ctx.r31.u32 + 4); }
  uint32_t Top(uint32_t state) const { return REX_LOAD_U32(state + 8); }

  void Invoke(uint32_t resume, PPCRegister& method) const {
    ctx.ctr.u64 = method.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  static uint64_t GuestPointer(uint32_t address) {
    return static_cast<int64_t>(static_cast<int32_t>(address));
  }

  void CreateScriptState() const {
    Enter(__savegprlr_29, 0x82BC7FB8, 112);
    ctx.r11.s64 = kRegistryPage;
    ctx.r6.u64 = 328;
    ctx.r5.u64 = ctx.r4.u64 = ctx.r3.u64 = 0;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 19040);
    Invoke(0x82BC7FDC, ctx.r29);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r30.u64 = 0;
      ctx.r6.u64 = 328;
      fable2_ui_initialize_allocated_script_state(base, ctx.r31.u32, ctx.r29.u32, ctx.r6.u32);
      ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
      ctx.r7.u64 = 1;
      ctx.r8.u64 = 97;
      ctx.r9.u64 = 0;
      ctx.r10.u64 = 9;
      ctx.ctr.u64 = 0;
      ctx.r11.s64 = -2101608448;
      ctx.r5.u64 = 0;
      ctx.r4.s64 = ctx.r11.s64 + 31776;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndSetjmp_822C0568, 0x82BC8108);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BC7D80, 0x82BC8118);
        ctx.r31.u64 = ctx.r30.u64;
      }
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_29, 112);
  }

  void RegisterScriptLibraries() const {
    Enter(__savegprlr_26, 0x82BC8180, 144);
    ctx.r11.s64 = -2113339392;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 += 2144;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r28.u64 = ctx.r11.u64 + 4;
      ctx.r26.u64 = 0;
      ctx.r27.u64 = 4;
      do {
        ctx.r5.u64 = 0;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32);
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessApply_8227B7E0, 0x82BC81B8);
        ctx.r30.u64 = REX_LOAD_U32(ctx.r28.u32 - 4);
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = Top(ctx.r31.u32);
          REX_STORE_U32(ctx.r11.u32 + 4, ctx.r26.u32);
        } else {
          const auto length = fable2_ui_measure_pool_string(base, ctx.r30.u32);
          ctx.r10.u64 = 0;
          ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
          ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
          ctx.r11.u64 = uint64_t(length) + 1;
          ctx.r9.u64 = length;
          ctx.r29.u64 = ctx.r9.u32;
          ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 68);
          ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 64);
          ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
          if (!ctx.cr6.lt) {
            ctx.r3.u64 = ctx.r31.u64;
            Call(ProcessLoopDispatch_8227B8B8, 0x82BC820C);
          }
          ctx.r5.u64 = ctx.r29.u64;
          ctx.r29.u64 = Top(ctx.r31.u32);
          ctx.r4.u64 = ctx.r30.u64;
          ctx.r3.u64 = ctx.r31.u64;
          Call(ComputeHash_8227BA30, 0x82BC8220);
          fable2_ui_write_script_value(base, ctx.r29.u32, ctx.r3.u32, ctx.r27.u32);
        }
        ctx.r5.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        ctx.r4.u64 = ctx.r11.u64 - 16;
        Call(IncrementAndCheckThreshold_8219EE00, 0x82BC8244);
        ctx.r28.u64 += 8;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    Leave(__restgprlr_26, 144);
  }

  void RegisterWidgetScripts() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const std::array apply_first{&ctx.r11, &ctx.r9, &ctx.r7, &ctx.r4};
    const std::array hash_first{&ctx.r10, &ctx.r8, &ctx.r6, &ctx.r11};
    const std::array apply_rest{&ctx.r10, &ctx.r8, &ctx.r6, &ctx.r4};
    const std::array hash_rest{&ctx.r9, &ctx.r7, &ctx.r5, &ctx.r11};
    for (size_t index = 0; ; ++index) {
      const auto registration = fable2_ui_widget_script_registration(index);
      if (registration.bytecode == 0) break;
      const size_t register_index = index % 4;
      const auto& apply_base = index < 4 ? apply_first : apply_rest;
      const auto& hash_base = index < 4 ? hash_first : hash_rest;
      apply_base[register_index]->u64 = GuestPointer((registration.bytecode + 0x8000) & 0xffff0000);
      ctx.r4.u64 = GuestPointer(registration.bytecode);
      ctx.r5.u64 = 0;
      ctx.r3.u64 = OwnerState();
      const uint32_t resume = 0x82BB2550 + 40 * index;
      Call(ProcessApply_8227B7E0, resume);
      hash_base[register_index]->s64 = kScriptLabelPage;
      ctx.r4.s64 = -10002;
      ctx.r3.u64 = OwnerState();
      ctx.r5.u64 = GuestPointer(registration.name);
      Call(ComputeStringHash_82BC5EB0, resume + 20);
    }
    ctx.r3.u64 = OwnerState();
    Call(ProcessAndProcessAndProcess55_82BB46A8, 0x82BB29A4);
    ctx.r3.u64 = OwnerState();
    Call(ProcessAndProcessAndProcess56_82BB5C90, 0x82BB29AC);
    ctx.r3.u64 = OwnerState();
    Call(ProcessAndProcessAndProcess57_82BBA1D8, 0x82BB29B4);
    ctx.r3.u64 = OwnerState();
    Call(ProcessAndProcessAndProcess58_82BBB3A8, 0x82BB29BC);
    LeaveInline(96, false);
  }

  void AssignIndex(uint32_t index, uint32_t resume) const {
    ctx.r5.u64 = index;
    ctx.r4.s64 = -10000;
    ctx.r3.u64 = OwnerState();
    Call(ProcessAndStoreIndexedValue_82BC5F48, resume);
  }

  void AppendTable(uint32_t resume) const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = OwnerState();
    Call(ProcessAndAppendNode_82BC5CD8, resume);
  }

  void InitializeScriptState() const {
    ctx.r11.s64 = -2113929216;
    ctx.r30.u64 = 0;
    ctx.r10.s64 = ctx.r11.s64 + 7796;
    ctx.r9.s64 = -2113273856;
    ctx.r8.s64 = kScriptLabelPage;
    fable2_ui_init_script_owner(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r27.u64 = ctx.r31.u64 + 24;
    ctx.r24.u64 = ctx.r4.u64;
    ctx.r4.u64 = 0;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = std::bit_cast<float>(REX_LOAD_U32(ctx.r9.u32 - 27468));
    ctx.r6.s64 = ctx.r8.s64 - 11500;
    ctx.r3.u64 = ctx.r27.u64;
    ctx.f1.u64 = ctx.f31.u64;
    ctx.r29.u64 = ctx.r31.u64 + 8;
    ctx.r28.u64 = ctx.r31.u64 + 16;
    Call(ProcessAndSerializeAndProcess2_82BB2CB8, 0x82BB0DE8);
    ctx.r7.s64 = kScriptLabelPage;
    ctx.r26.u64 = ctx.r31.u64 + 72;
    ctx.f1.u64 = ctx.f31.u64;
    ctx.r4.u64 = 0;
    ctx.r6.s64 = ctx.r7.s64 - 11480;
    ctx.r3.u64 = ctx.r26.u64;
    Call(ProcessAndSerializeAndProcess2_82BB2CB8, 0x82BB0E04);
    ctx.r6.s64 = kRegistryPage;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r6.u32 + 19040);
    Call(ProcessAndProcessAndProcess94_82BC7FB0, 0x82BB0E14);
    REX_STORE_U32(ctx.r31.u32 + 4, ctx.r3.u32);
    ctx.r7.u64 = 6;
    ctx.r5.u64 = 0;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
    ctx.r4.u64 = 50;
    Call(ProcessAndDispatchAndProcess27_82BC62B8, 0x82BB0E2C);
    ctx.r5.s64 = kRegistryPage;
    ctx.r3.u64 = OwnerState();
    ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 19044);
    Invoke(0x82BB0E40, ctx.r4);

    ctx.r3.u64 = OwnerState();
    ctx.r25.u64 = 2;
    ctx.r11.u64 = Top(ctx.r3.u32);
    ctx.r10.u64 = fable2_ui_push_script_widget_pointer(base, ctx.r3.u32, ctx.r24.u32);
    AssignIndex(1, 0x82BB0E70);
    AppendTable(0x82BB0E80);
    AssignIndex(2, 0x82BB0E90);
    ctx.r9.u64 = OwnerState();
    ctx.r8.u64 = Top(ctx.r9.u32);
    ctx.r7.u64 = fable2_ui_push_script_widget_pointer(base, ctx.r9.u32, ctx.r27.u32);
    ctx.r11.u64 = ctx.r7.u64 - 8;
    AssignIndex(4, 0x82BB0EBC);
    ctx.r6.u64 = OwnerState();
    ctx.r11.u64 = Top(ctx.r6.u32);
    fable2_ui_push_script_widget_pointer(base, ctx.r6.u32, ctx.r26.u32);
    ctx.r11.u64 += 8;
    AssignIndex(5, 0x82BB0EE8);
    AppendTable(0x82BB0EF8);
    AssignIndex(6, 0x82BB0F08);
  }

  void ExecuteStartupScripts() const {
    ctx.r3.u64 = ctx.r1.u64 + 128;
    Call(ProcessAndInitializeAndProcess3_82BBB1C8, 0x82BB0F10);
    ctx.r10.s64 = -2112946176;
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = OwnerState();
    ctx.r5.s64 = ctx.r10.s64 + 10316;
    Call(ProcessAndHashString2_821E1408, 0x82BB0F24);
    ctx.r9.s64 = -2112946176;
    ctx.r5.u64 = 10;
    ctx.r3.u64 = OwnerState();
    ctx.r4.s64 = ctx.r9.s64 + 10116;
    Call(InsertHashEntry_8219CDA8, 0x82BB0F38);
    ctx.r27.u64 = OwnerState();
    ctx.r11.u64 = Top(ctx.r27.u32);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 - 16);
    Call(DispatchValue_821CF230, 0x82BB0F4C);
    ctx.r8.u64 = ctx.r3.u64;
    ctx.r11.u64 = Top(ctx.r27.u32);
    ctx.r3.u64 = ctx.r1.u64 + 104;
    const auto copy = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r8.u32);
    ctx.r7.u64 = copy.payload;
    ctx.r6.u64 = copy.kind;
    Call(GetTimebase_8221EB58, 0x82BB0F6C);
    ctx.r6.u64 = OwnerState();
    ctx.r5.u64 = 15u << 16;
    ctx.r8.u64 = REX_LOAD_U64(Local(104));
    ctx.r9.s64 = -2101608448;
    ctx.r3.u64 = REX_LOAD_U64(Local(144));
    REX_STORE_U32(Local(84), 0);
    ctx.r4.s64 = ctx.r9.s64 + 24864;
    const auto ticks = fable2_ui_script_timer_ratio(ctx.r8.u64, ctx.r3.s64);
    ctx.r10.u64 = ticks.product;
    ctx.r9.u64 = Top(ctx.r6.u32);
    ctx.r8.u64 = ticks.ratio;
    ctx.r7.u64 = 0;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r11.s64 = ctx.r8.s32;
    REX_STORE_U64(Local(112), ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    ctx.r10.u64 = uint64_t(Top(ctx.r6.u32)) + 8;
    fable2_ui_push_script_widget_number(base, ctx.r6.u32, ctx.f12.f64);
    ctx.r3.u64 = OwnerState();
    ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
    ctx.r11.u64 = uint64_t(Top(ctx.r3.u32)) - 16;
    REX_STORE_U32(Local(80), ctx.r11.u32);
    ctx.r6.u64 = ctx.r11.u64 - ctx.r9.u64;
    Call(ProcessAndGuardedDispatch_822C05F8, 0x82BB0FE8);
    ctx.r11.u64 = OwnerState();
    const auto reset = fable2_ui_clear_script_to_frame(base, ctx.r11.u32);
    ctx.r8.u64 = reset.cleared ? reset.top : reset.bottom;
    ctx.r7.u64 = reset.cleared ? reset.bottom : reset.top;
    if (reset.cleared) {
      ctx.r9.u64 = reset.next;
      ctx.r10.u64 = reset.next - 8;
    }
    ctx.cr6.compare<uint32_t>(reset.top, reset.bottom, ctx.xer);
    ctx.r10.u64 = reset.bottom;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess53_82BB2528, 0x82BB1030);
  }

  void ReleaseTemporaryLabel(uint32_t offset, uint32_t resume, bool clear) const {
    ctx.r11.u64 = REX_LOAD_U32(Local(offset));
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r10.u64 = REX_LOAD_U16(Local(offset + 6));
    ctx.r29.u64 = ctx.r11.u64;
    ctx.r11.u64 = ctx.r10.u64;
    ctx.r27.u64 = ctx.r11.u64 + 1;
    Call(GetSingleton_82BA8718, resume);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r5.u64 = ctx.r27.u64;
    Call(ProcessIndexedRegion_82BA9068, resume + 12);
    if (clear) fable2_ui_clear_widget_owner_name(base, ctx.r1.u32, offset);
  }

  void SetScriptOwnerLabels() const {
    ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32);
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 76);
    Invoke(0x82BB1048, ctx.r8);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ProcessAndProcessAndProcess46_82BAA238, 0x82BB1054);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BB1060);
    ReleaseTemporaryLabel(88, 0x82BB1080, true);
    ReleaseTemporaryLabel(96, 0x82BB10B8, true);
    fable2_ui_clear_widget_owner_name(base, ctx.r1.u32, 80);
    ctx.r11.s64 = -2113929216;
    ctx.r5.s64 = -1;
    ctx.r4.s64 = ctx.r11.s64 + 3224;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(StringInsert_82BA8850, 0x82BB10F0);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BB10FC);
    ctx.r30.u64 = REX_LOAD_U32(Local(80));
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(Local(86));
      ctx.r29.u64 = ctx.r11.u64 + 1;
      Call(GetSingleton_82BA8718, 0x82BB1114);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r29.u64;
      Call(ProcessIndexedRegion_82BA9068, 0x82BB1120);
    }
  }

  void InitializeWidgetScript() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_24, 0x82BB0D80);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 80, ctx.f31.u64);
    Frame(240);
    ctx.r31.u64 = ctx.r3.u64;
    InitializeScriptState();
    ExecuteStartupScripts();
    SetScriptOwnerLabels();
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r1.u64 += 240;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 80);
    __restgprlr_24(ctx, base);
  }
};

}  // namespace

#define UI_CALLEE(...)
#define UI_ENTRY(address, symbol, operation)                         \
  extern "C" REX_FUNC(symbol) {                                      \
    const uint32_t self = ctx.r3.u32;                                \
    if (fable2::functrace::enabled()) {                               \
      __imp__##symbol(ctx, base);                                    \
    } else {                                                        \
      ScriptRegistration{{ctx, base}}.operation();                  \
    }                                                               \
    if constexpr (address == 0x82BB2528) {                           \
      fable2_gui_note_script_registration(ctx, base, self);          \
    }                                                               \
  }
#include "RustUiScriptRegistration.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
