#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <cstring>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiFontRoutes.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

DECLARE_REX_FUNC(sub_82C0FB78);
DECLARE_REX_FUNC(sub_82C10B90);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1563_82C0FFF8);

DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(Construct20ByteNode_82C474E0);
DECLARE_REX_FUNC(ProcessAndConstructTree_82C023A8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess367_82C00760);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2513_82C10608);
DECLARE_REX_FUNC(ProcessAndProcessElements_82C02518);
DECLARE_REX_FUNC(ProcessAndValidateAndProcess3_8273F9D8);
DECLARE_REX_FUNC(UIFont_EmitGlyphQuad);
DECLARE_REX_FUNC(sub_82C0B618);
DECLARE_REX_FUNC(sub_82C0C918);
DECLARE_REX_FUNC(sub_82C0CE28);
DECLARE_REX_FUNC(sub_82C0D558);
DECLARE_REX_FUNC(sub_82C0D5C0);
DECLARE_REX_FUNC(sub_82C0E400);

// Declare previously ported destinations used by the direct forwarding entries.
#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement)
#define UI_CALLEE(...)
#include "RustUiRecords.inc"
#include "RustUiEntries.inc"
#include "RustUiMethods.inc"
#include "RustUiTextObject.inc"
#include "RustUiFlow.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

namespace {

struct TreeDescriptors { int64_t base, object, inner, tree; };
struct TreeCursor { uint32_t head, node; uint64_t cursor; };
struct ChildPosition { uint32_t owner, next, next_owner; };
struct GlyphBound { double tested; uint64_t source; };

extern "C" {
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
ChildPosition fable2_ui_text_resources_next(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_resources_write_vector(uint8_t*, uint32_t, const uint8_t*);
void fable2_ui_text_resources_read_vector(uint8_t*, uint32_t, uint8_t*);
TreeCursor fable2_ui_text_registry_begin(uint8_t*, uint32_t, uint32_t, bool);
TreeDescriptors fable2_ui_font_route_open_tree(uint8_t*, uint32_t);
void fable2_ui_font_route_init_tree(uint8_t*, uint32_t);
void fable2_ui_font_route_glyph_query(uint8_t*, uint32_t, uint32_t, double);
GlyphBound fable2_ui_font_route_glyph_bound(uint8_t*, uint32_t, uint64_t, double);
}

struct FontRouteCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Forward(uint32_t offset, PPCFunc* target) const {
    ctx.r3.u64 = Field(ctx.r3.u32, offset);
    target(ctx, base);
  }

  void WithTreeBinding() const {
    Enter(__savegprlr_29, 0x82BFFFB8, 112);
    ctx.r11.s64 = -2113863680;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.s64 = ctx.r11.s64 - 23744;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r29.u64;
    Call(ProcessAndConstructTree_82C023A8, 0x82BFFFDC);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = Field(ctx.r31.u32, 4);
    Call(ProcessAndDispatchGrowAndProcess_82C1D970, 0x82BFFFE8);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessElements_82C02518, 0x82BFFFF8);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 112);
  }

  void ClearIfReady() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = Field(ctx.r31.u32, 12);
    Call(sub_82C12AE0, 0x82C0006C);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    const bool clear = !ctx.cr6.eq;
    if (clear) {
      ctx.r3.u64 = Field(ctx.r31.u32, 12);
      Call(sub_82C0E320, 0x82C00080);
    }
    ctx.r3.u64 = clear;
    LeaveInline(96, false);
  }

  void StoreLayout() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    ctx.r3.u64 = Field(ctx.r3.u32, 12);
    Call(sub_82C0B618, 0x82C000DC);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void CreateWrapped(PPCFunc* constructor, uint32_t resume) const {
    EnterInline(96, false);
    ctx.r4.u64 = Field(ctx.r4.u32, 12);
    ctx.r31.u64 = ctx.r3.u64;
    Call(constructor, resume);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void ClearChildren() const {
    Enter(__savegprlr_29, 0x82C0E328, 112);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r29.u64 + 60;
    ctx.r31.u64 = Field(ctx.r29.u32, 60);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82C0D558, 0x82C0E348);
      const auto step = fable2_ui_text_resources_next(base, ctx.r31.u32, ctx.r30.u32, 16);
      ctx.r11.u64 = step.owner;
      ctx.r31.u64 = step.next;
      if (step.next) {
        ctx.r11.u64 = step.next_owner;
        if (step.next_owner != ctx.r30.u32) ctx.r31.u64 = 0;
      }
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r29.u64 + 572;
    Call(sub_82C0CE28, 0x82C0E380);
    Leave(__restgprlr_29, 112);
  }

  void PublishObject(bool vector, uint32_t resume) const {
    const uint32_t owner_offset = vector ? 28 : 52;
    const uint32_t list_offset = vector ? 72 : 60;
    fable2_ui_font_set_child(base, ctx.r31.u32, owner_offset, ctx.r29.u32);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r29.u64 + list_offset;
    Call(sub_82C0E400, resume);
    ctx.r5.u64 = ctx.r31.u64 + 4;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess367_82C00760, resume + 0x10);
  }

  void AllocateObject(bool vector) const {
    const uint32_t frame = vector ? 128 : 112;
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, vector ? 0x82C0F368 : 0x82C10378);
    if (vector) {
      ctx.r12.s64 = -48;
      fable2_ui_text_resources_write_vector(base, ctx.r1.u32 - 48, ctx.v127.u8);
    }
    Frame(frame);
    ctx.r30.u64 = ctx.r3.u64;
    if (vector) std::memcpy(ctx.v127.u8, ctx.v1.u8, sizeof(ctx.v1.u8));
    ctx.r3.u64 = 64;
    ctx.r29.u64 = ctx.r4.u64;
    Call(Allocate_OrDbgBreak_8221F388, vector ? 0x82C0F388 : 0x82C1038C);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      if (vector) {
        std::memcpy(ctx.v1.u8, ctx.v127.u8, sizeof(ctx.v1.u8));
        Call(sub_82C0D5C0, 0x82C0F398);
      } else {
        Call(sub_82C0F7E8, 0x82C10398);
      }
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 0;
      fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, false);
    } else {
      PublishObject(vector, vector ? 0x82C0F3D4 : 0x82C103CC);
    }
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r1.u64 += frame;
    if (vector) {
      ctx.r0.s64 = -48;
      fable2_ui_text_resources_read_vector(base, ctx.r1.u32 - 48, ctx.v127.u8);
    }
    __restgprlr_29(ctx, base);
  }

  void ConstructTreeObject() const {
    Enter(__savegprlr_29, 0x82C0F7F0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    const auto tables = fable2_ui_font_route_open_tree(base, ctx.r31.u32);
    ctx.r10.s64 = tables.base;
    ctx.r9.s64 = tables.object;
    ctx.r30.u64 = 0;
    ctx.r8.s64 = tables.inner;
    ctx.r7.s64 = tables.base;
    ctx.r11.u64 = ctx.r31.u64 + 40;
    ctx.r6.s64 = tables.tree;
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Call(Construct20ByteNode_82C474E0, 0x82C0F84C);
    ctx.r5.s64 = tables.base;
    ctx.r29.u64 = ctx.r31.u64 + 60;
    ctx.r4.s64 = tables.tree;
    ctx.r3.u64 = ctx.r29.u64;
    fable2_ui_font_route_init_tree(base, ctx.r31.u32);
    Call(AtomicIncrement3_821F7798, 0x82C0F86C);
    ctx.r11.s64 = -2113011712;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r4.s64 = ctx.r11.s64 - 11832;
    Call(Construct16Byte_82275368, 0x82C0F87C);
    fable2_ui_font_set_child(base, ctx.r31.u32, 8, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 112);
  }

  bool HasElement(uint32_t tree) const {
    const uint32_t owner = ctx.r11.u32;
    ctx.cr6.compare<uint32_t>(owner, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(owner, tree, ctx.xer);
    if (!owner || owner != tree) ppc_trap(ctx, base, 22);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.cr6.compare<uint32_t>(owner, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = Field(owner, 4);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    return true;
  }

  void DispatchTree() const {
    Enter(__savegprlr_29, 0x82C102D8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r11.u64 = ctx.r31.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r10.u64 = fable2_ui_text_registry_begin(base, ctx.r31.u32, ctx.r1.u32 + 80, false).node;
    for (;;) {
      ctx.r9.u64 = Field(ctx.r31.u32, 4);
      if (!HasElement(ctx.r31.u32)) break;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r3.u64 = Field(ctx.r10.u32, 16);
      ctx.r4.u64 = ctx.r30.u64;
      Call(sub_82C0C918, 0x82C10348);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndValidateAndProcess3_8273F9D8, 0x82C10350);
      ctx.r10.u64 = Field(ctx.r1.u32, 84);
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1563_82C0FFF8, 0x82C10364);
    Leave(__restgprlr_29, 128);
  }

  void LookupGlyph() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82C106B0);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 40, ctx.f31.u64);
    Frame(128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 156;
    ctx.f31.f64 = ctx.f1.f64;
    ctx.r30.u64 = ctx.r31.u64 + 84;
    fable2_ui_font_route_glyph_query(base, ctx.r1.u32, ctx.r4.u32, ctx.f31.f64);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r29.u64 = ctx.r6.u64;
    Call(ProcessAndProcessAndProcess2513_82C10608, 0x82C106E0);
    ctx.r11.u64 = Field(ctx.r1.u32, 80);
    ctx.r9.u64 = Field(ctx.r31.u32, 88);
    ctx.r10.u64 = Field(ctx.r1.u32, 84);
    if (HasElement(ctx.r30.u32)) {
      ctx.fpscr.disableFlushMode();
      const auto bound = fable2_ui_font_route_glyph_bound(
          base, ctx.r10.u32, ctx.r1.u64 + 164, ctx.f31.f64);
      ctx.f0.f64 = bound.tested;
      ctx.r11.u64 = ctx.r10.u64 + 16;
      ctx.cr6.compare(ctx.f31.f64, ctx.f0.f64);
      ctx.r5.u64 = bound.source;
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r4.u64 = Field(ctx.r31.u32, 648);
      ctx.r3.u64 = ctx.r11.u64 + 8;
      Call(UIFont_EmitGlyphQuad, 0x82C10760);
    }
    ctx.r1.u64 += 128;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
    __restgprlr_29(ctx, base);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)        \
  extern "C" REX_FUNC(symbol) {                          \
    if (fable2::functrace::enabled()) {                   \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    FontRouteCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_HOOK(address, symbol, replacement)
#define UI_CALLEE(...)
#include "RustUiFontRoutes.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_font_lookup_glyph) {
  if (fable2::functrace::enabled()) {
    __imp__UIFont_LookupGlyph(ctx, base);
    return;
  }
  FontRouteCall{{ctx, base}}.LookupGlyph();
}

extern "C" REX_FUNC(fable2_rust_render_with_font) {
  if (fable2::functrace::enabled()) {
    __imp__UIText_RenderWithFont(ctx, base);
    return;
  }
  FontRouteCall{{ctx, base}}.Forward(12, UIFont_LookupGlyph);
}

#endif
