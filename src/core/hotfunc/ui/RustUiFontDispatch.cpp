#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <cstring>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiFontDispatch.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1811_82C00018);
DECLARE_REX_FUNC(ProcessAndVcallAndClear3_822ADE08);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess10_82C0B768);

namespace {

constexpr int64_t kFloatConstants = -2113929216;

struct RendererState { int64_t globals; uint32_t renderer, zeros; bool present; };
struct ObjectTables { int64_t base, table, inner; uint32_t owned; };
struct ScalarBinding { uint32_t source, flags, resource; bool enabled; };

extern "C" {
RendererState fable2_ui_font_dispatch_renderer(uint8_t*);
ObjectTables fable2_ui_font_dispatch_initialize(uint8_t*, uint32_t, const uint8_t*);
ObjectTables fable2_ui_font_dispatch_destroy(uint8_t*, uint32_t, bool);
bool fable2_ui_font_dispatch_bind(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
double fable2_ui_font_dispatch_limit(uint8_t*, bool);
ScalarBinding fable2_ui_font_dispatch_scalar(uint8_t*, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
void fable2_ui_text_resources_write_vector(uint8_t*, uint32_t, const uint8_t*);
void fable2_ui_text_resources_read_vector(uint8_t*, uint32_t, uint8_t*);
}

struct FontDispatchCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void GetRenderer() const {
    const auto state = fable2_ui_font_dispatch_renderer(base);
    ctx.r11.s64 = state.globals;
    ctx.r3.u64 = state.renderer;
  }

  void HasRenderer() const {
    const auto state = fable2_ui_font_dispatch_renderer(base);
    ctx.r11.u64 = state.renderer;
    ctx.r10.u64 = state.zeros;
    ctx.r9.u64 = !state.present;
    ctx.r3.u64 = state.present;
  }

  void SaveReturn() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
  }

  void RestoreReturn(uint32_t frame) const {
    ctx.r1.u64 += frame;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void SaveFloat(uint32_t offset) const {
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - offset, ctx.f31.u64);
  }

  void RestoreFloat(uint32_t offset) const {
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - offset);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void RenderFrame(PPCFunc* callback, uint32_t resume) const {
    SaveReturn();
    Frame(96);
    GetRenderer();
    Call(callback, resume);
    RestoreReturn(96);
  }

  void Submit(PPCFunc* callback, uint32_t resume) const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    GetRenderer();
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    Call(callback, resume);
    LeaveInline(112, true);
  }

  void SubmitVectors() const {
    SaveReturn();
    SaveFloat(16);
    ctx.r12.s64 = -64;
    fable2_ui_text_resources_write_vector(base, ctx.r1.u32 - 64, ctx.v125.u8);
    ctx.r12.s64 = -48;
    fable2_ui_text_resources_write_vector(base, ctx.r1.u32 - 48, ctx.v126.u8);
    ctx.r12.s64 = -32;
    fable2_ui_text_resources_write_vector(base, ctx.r1.u32 - 32, ctx.v127.u8);
    Frame(160);
    std::memcpy(ctx.v127.u8, ctx.v1.u8, 16);
    ctx.f31.f64 = ctx.f1.f64;
    std::memcpy(ctx.v126.u8, ctx.v2.u8, 16);
    std::memcpy(ctx.v125.u8, ctx.v3.u8, 16);
    GetRenderer();
    ctx.fpscr.disableFlushMode();
    Call(ProcessAndProcessAndProcess1564_82C13038, 0x82BFFCB8);
    RestoreReturn(160);
    ctx.r0.s64 = -64;
    fable2_ui_text_resources_read_vector(base, ctx.r1.u32 - 64, ctx.v125.u8);
    ctx.r0.s64 = -48;
    fable2_ui_text_resources_read_vector(base, ctx.r1.u32 - 48, ctx.v126.u8);
    ctx.r0.s64 = -32;
    fable2_ui_text_resources_read_vector(base, ctx.r1.u32 - 32, ctx.v127.u8);
    RestoreFloat(16);
  }

  void SubmitScalar(bool range, PPCFunc* callback, uint32_t resume) const {
    SaveReturn();
    if (range) REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    const uint32_t float_offset = range ? 32 : 24;
    SaveFloat(float_offset);
    Frame(112);
    if (range) ctx.r31.u64 = ctx.r3.u64;
    ctx.f31.f64 = ctx.f1.f64;
    if (range) ctx.r30.u64 = ctx.r4.u64;
    else ctx.r31.u64 = ctx.r4.u64;
    GetRenderer();
    if (range) ctx.r4.u64 = ctx.r31.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = ctx.f31.f64;
    ctx.r5.u64 = range ? ctx.r30.u64 : ctx.r31.u64;
    Call(callback, resume);
    RestoreReturn(112);
    RestoreFloat(float_offset);
    if (range) ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void ApplyResource() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    GetRenderer();
    ctx.r4.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1565_82C13060, 0x82BFFDA8);
    LeaveInline(96, false);
  }

  void MakeResource() const {
    Enter(__savegprlr_26, 0x82BFFE58, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r27.u64 = ctx.r7.u64;
    ctx.r26.u64 = ctx.r8.u64;
    GetRenderer();
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r7.u64 = ctx.r28.u64;
    ctx.r8.u64 = ctx.r27.u64;
    ctx.r9.u64 = ctx.r26.u64;
    Call(ProcessAndProcessAndProcess2304_82C144E8, 0x82BFFE98);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_26, 144);
  }

  void BorrowResource() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    GetRenderer();
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1968_82C14BC0, 0x82BFFECC);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void VectorResource() const {
    SaveReturn();
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.r12.s64 = -32;
    fable2_ui_text_resources_write_vector(base, ctx.r1.u32 - 32, ctx.v127.u8);
    Frame(112);
    ctx.r31.u64 = ctx.r3.u64;
    std::memcpy(ctx.v127.u8, ctx.v1.u8, 16);
    GetRenderer();
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82C13B58, 0x82BFFF1C);
    ctx.r3.u64 = ctx.r31.u64;
    RestoreReturn(112);
    ctx.r0.s64 = -32;
    fable2_ui_text_resources_read_vector(base, ctx.r1.u32 - 32, ctx.v127.u8);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void ConstructResource() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82BFFF48);
    SaveFloat(40);
    Frame(128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.f31.f64 = ctx.f1.f64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    GetRenderer();
    ctx.r4.u64 = ctx.r3.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = ctx.f31.f64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r29.u64;
    Call(ConstructAndProcess20Byte_82C13E48, 0x82BFFF7C);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r1.u64 += 128;
    RestoreFloat(40);
    __restgprlr_29(ctx, base);
  }

  void AssignPair(uint32_t assign, uint64_t pair) const {
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = pair;
    Call(ProcessAndVcallAndProcess10_82C0B768, assign);
  }

  void ReleaseMember(uint32_t object, uint32_t offset, uint32_t resume) const {
    ctx.r3.u64 = Field(object, offset);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(4, resume);
  }

  void OpenVectorObject() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto object = fable2_ui_font_dispatch_initialize(base, ctx.r31.u32, ctx.v1.u8);
    ctx.r10.s64 = object.base;
    ctx.r9.s64 = object.table;
    ctx.r8.s64 = object.inner;
    ctx.r11.u64 = 0;
    ctx.r7.u64 = 48;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r30.u64 = ctx.r31.u64 + 36;
    Call(sub_82BFFEE8, 0x82C0D630);
    AssignPair(0x82C0D63C, ctx.r30.u64);
    ReleaseMember(ctx.r1.u32, 84, 0x82C0D658);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void ConfigurePrimary() const {
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r30.u64 = ctx.r31.u64 + 20;
    Call(ProcessAndProcessAndProcess1965_82BFFEA8, 0x82C0D8EC);
    AssignPair(0x82C0D8F8, ctx.r30.u64);
    ReleaseMember(ctx.r1.u32, 84, 0x82C0D914);
    ctx.r3.u64 = Field(ctx.r30.u32, 0);
    ctx.r11.s64 = kFloatConstants;
    fable2_ui_text_buffer_clear_pair(base, ctx.r1.u32 + 80, true);
    ctx.r5.u64 = 0;
    auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 12);
    ctx.r10.u64 = method.table;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_font_dispatch_limit(base, false);
    ctx.r9.u64 = method.method;
    ctx.ctr.u64 = ctx.r9.u64;
    ctx.lr = 0x82C0D93C;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r3.u64 = Field(ctx.r30.u32, 0);
    ctx.r8.s64 = kFloatConstants;
    ctx.r5.u64 = Field(ctx.r31.u32, 8);
    method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 12);
    ctx.r7.u64 = method.table;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_font_dispatch_limit(base, true);
    ctx.r6.u64 = method.method;
    ctx.ctr.u64 = ctx.r6.u64;
    ctx.lr = 0x82C0D95C;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r3.u64 = Field(ctx.r31.u32, 4);
    ctx.r4.u64 = ctx.r30.u64;
    method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 28);
    ctx.r5.u64 = method.table;
    ctx.r11.u64 = method.method;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82C0D974;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void BindTextObject() const {
    Enter(__savegprlr_29, 0x82C0D8C0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = 0;
    const bool primary =
        fable2_ui_font_dispatch_bind(base, ctx.r31.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (primary) ConfigurePrimary();
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r30.u64 = ctx.r31.u64 + 28;
    Call(ProcessAndProcessAndProcess1965_82BFFEA8, 0x82C0D980);
    AssignPair(0x82C0D98C, ctx.r30.u64);
    ReleaseMember(ctx.r1.u32, 92, 0x82C0D9A8);
    ctx.r3.u64 = Field(ctx.r31.u32, 4);
    ctx.r4.u64 = ctx.r30.u64;
    fable2_ui_text_buffer_clear_pair(base, ctx.r1.u32 + 88, true);
    Invoke(28, 0x82C0D9C8);
    Leave(__restgprlr_29, 128);
  }

  void SetResourceScalar(uint32_t slot, uint32_t save, uint32_t borrow) const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, save);
    SaveFloat(40);
    Frame(128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.f31.f64 = ctx.f1.f64;
    ctx.r29.u64 = ctx.r5.u64;
    const auto binding = fable2_ui_font_dispatch_scalar(base, ctx.r30.u32);
    ctx.r11.u64 = binding.source;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = binding.flags;
      ctx.r10.u64 = binding.flags & 1;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    }
    if (binding.enabled) {
      ctx.r11.u64 = binding.resource;
      ctx.r31.u64 = ctx.r30.u64 + 20;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndProcessAndProcess1965_82BFFEA8, borrow);
        AssignPair(borrow + 0x0c, ctx.r31.u64);
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndVcallAndClear3_822ADE08, borrow + 0x14);
        ctx.r3.u64 = Field(ctx.r30.u32, 4);
        ctx.r4.u64 = ctx.r31.u64;
        Invoke(28, borrow + 0x2c);
      }
      ctx.r3.u64 = Field(ctx.r31.u32, 0);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.fpscr.disableFlushMode();
      ctx.f1.f64 = ctx.f31.f64;
      Invoke(slot, borrow + 0x48);
    }
    ctx.r1.u64 += 128;
    RestoreFloat(40);
    __restgprlr_29(ctx, base);
  }

  void DestroyTextObject() const {
    Enter(__savegprlr_28, 0x82C0D7E0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    const auto initial = fable2_ui_font_dispatch_destroy(base, ctx.r31.u32, true);
    ctx.r11.s64 = initial.base;
    ctx.r10.s64 = initial.table;
    ctx.r3.u64 = initial.owned;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(0, 0x82C0D818);
      fable2_ui_font_set_child(base, ctx.r31.u32, 4, 0);
    }
    ctx.r29.u64 = ctx.r31.u64 + 72;
    ReleaseMember(ctx.r31.u32, 76, 0x82C0D83C);
    fable2_ui_text_buffer_clear_pair(base, ctx.r29.u32, true);
    ctx.r3.u64 = ctx.r31.u64 + 68;
    Call(DestructRefCounted_82214F08, 0x82C0D84C);
    const auto inner = fable2_ui_font_dispatch_destroy(base, ctx.r31.u32, false);
    ctx.r11.s64 = inner.base;
    ctx.r29.u64 = ctx.r31.u64 + 28;
    ctx.r10.s64 = inner.table;
    ReleaseMember(ctx.r31.u32, 32, 0x82C0D878);
    fable2_ui_text_buffer_clear_pair(base, ctx.r29.u32, true);
    ctx.r28.u64 = ctx.r31.u64 + 20;
    ReleaseMember(ctx.r31.u32, 24, 0x82C0D8A0);
    fable2_ui_text_buffer_clear_pair(base, ctx.r28.u32, true);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1811_82C00018, 0x82C0D8B0);
    Leave(__restgprlr_28, 128);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                             \
    if (fable2::functrace::enabled()) {                      \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    FontDispatchCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiFontDispatch.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
