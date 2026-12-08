#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextLayout.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(BinarySearch_82C0BC08);
DECLARE_REX_FUNC(ByteValueCheck_82CBC678);
DECLARE_REX_FUNC(FindTreeLeaf_825CB448);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1549_82BFCB68);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1550_82BFCBD8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1555_82BFFC68);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1562_82C0B6A8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1802_82289530);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1817_82C55338);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1881_82C0B7F8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1991_82C0F998);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2060_82C0B288);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2474_82C0B958);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2475_82C0CEC8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2476_82C0DF28);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2477_82C0E388);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2478_82C10498);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2505_82C0B9C8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2513_82C10608);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess367_82C00760);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess681_82C0DD48);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess682_82C0EBF8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess869_82C0CDC8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess961_82C0D488);
DECLARE_REX_FUNC(ProcessAndValidateAndProcess3_8273F9D8);
DECLARE_REX_FUNC(ProcessAndVcallAndClear3_822ADE08);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess10_82C0B768);
DECLARE_REX_FUNC(ProcessEvent_Thunk_8223E950);
DECLARE_REX_FUNC(sub_82C0B8C0);
DECLARE_REX_FUNC(sub_82C0E320);

namespace {

struct Position { double x, y, z; uint32_t flags; };
struct GlyphRange { double first, last; };
struct GlyphSpan { uint32_t start, span; uint64_t elapsed; };
struct GlyphInterpolation {
  float position;
  double span_wide, elapsed_wide, span, elapsed, delta, progress;
};
struct GlyphMeasurement { GlyphInterpolation metrics; double end; };
struct ChildPosition { uint32_t owner, next, next_owner; };
struct TreeCursor { uint32_t head, node; uint64_t cursor; };
struct AppendState { uint32_t tested, tail; bool existing; };
struct Pair { uint32_t first, second; };
struct Binding { uint8_t dirty; uint32_t primary, secondary, first_owner, second_owner; };
struct SearchResult { uint32_t status, offset, record; };
struct Tally { uint32_t previous, updated; };

extern "C" {
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
void fable2_ui_text_lifetime_attach_event(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_resources_read_vector(uint8_t*, uint32_t, uint8_t*);
void fable2_ui_text_resources_write_vector(uint8_t*, uint32_t, const uint8_t*);
ChildPosition fable2_ui_text_resources_next(uint8_t*, uint32_t, uint32_t, uint32_t);
TreeCursor fable2_ui_text_registry_begin(uint8_t*, uint32_t, uint32_t, bool);
SearchResult fable2_ui_text_assembly_result(uint8_t*, uint32_t, uint32_t, uint32_t);
Tally fable2_ui_text_lifetime_query_tally(uint8_t*, uint32_t, bool);
double fable2_ui_expand_float(uint32_t);
void fable2_ui_text_layout_set_flag(uint8_t*, uint32_t, uint32_t, uint8_t);
uint8_t fable2_ui_text_layout_flag(uint8_t*, uint32_t, uint32_t);
Position fable2_ui_text_layout_position(uint8_t*, uint32_t, uint32_t, const uint8_t*);
GlyphRange fable2_ui_text_layout_glyph_range(uint8_t*, uint32_t, uint32_t, uint32_t);
GlyphSpan fable2_ui_text_layout_glyph_span(uint8_t*, uint32_t, uint32_t);
double fable2_ui_text_layout_glyph_value(uint8_t*, uint32_t, uint32_t);
GlyphMeasurement fable2_ui_text_layout_measure_glyph(uint8_t*, uint32_t, uint32_t, uint32_t,
                                                    uint32_t, uint32_t);
uint32_t fable2_ui_text_layout_redirect(uint8_t*, uint32_t, uint32_t, uint32_t);
AppendState fable2_ui_text_layout_append(uint8_t*, uint32_t, uint32_t, uint32_t);
Pair fable2_ui_text_layout_assign_pair(uint8_t*, uint32_t, uint32_t);
Binding fable2_ui_text_layout_mirror_binding(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_layout_advance_frame(uint8_t*, uint32_t, uint32_t);
double fable2_ui_text_layout_vectors(uint8_t*, uint32_t, uint8_t*, uint8_t*, uint8_t*);
}

struct TextLayoutCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  uint8_t Byte(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_layout_flag(base, object, offset);
  }

  void Set(uint32_t object, uint32_t offset, uint32_t value) const {
    fable2_ui_font_set_child(base, object, offset, value);
  }

  void Byte(uint32_t object, uint32_t offset, uint8_t value) const {
    fable2_ui_text_layout_set_flag(base, object, offset, value);
  }

  void Compare(uint32_t value) const {
    ctx.cr6.compare<uint32_t>(value, 0, ctx.xer);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Release(uint32_t reference, uint32_t resume) const {
    ctx.r3.u64 = reference;
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) Invoke(4, resume);
  }

  void ReleaseOwnedPair(uint32_t pair, uint32_t resume) const {
    Release(Field(pair, 4), resume);
    fable2_ui_text_buffer_clear_pair(base, pair, true);
  }

  void Retain(uint32_t reference, uint32_t resume) const {
    Compare(reference);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = reference;
      Invoke(0, resume);
    }
  }

  void ClearOut(uint32_t out) const {
    ctx.r11.u64 = 0;
    fable2_ui_text_buffer_clear_pair(base, out, false);
  }

  void StorePosition() const {
    ctx.r9.u64 = ctx.r1.u64 - 16;
    ctx.r8.u64 = ctx.r9.u64;
    ctx.r11.u64 = ctx.r1.u64 - 32;
    ctx.fpscr.disableFlushMode();
    const auto position = fable2_ui_text_layout_position(base, ctx.r3.u32, ctx.r1.u32, ctx.v1.u8);
    ctx.r10.u64 = position.flags;
    ctx.r7.u64 = position.flags | 2048;
    ctx.f13.f64 = position.x;
    ctx.f12.f64 = position.y;
    ctx.f0.f64 = position.z;
  }

  void RequireOwner(uint32_t owner, uint32_t tree) const {
    Compare(owner);
    if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(owner, tree, ctx.xer);
    if (ctx.cr6.eq && owner) return;
    ppc_trap(ctx, base, 22);
  }

  bool CursorHasNode(uint32_t sentinel, PPCRegister& owner, uint32_t node) const {
    ctx.cr6.compare<uint32_t>(node, sentinel, ctx.xer);
    if (ctx.cr6.eq) return false;
    Compare(owner.u32);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    owner.u64 = Field(owner.u32, 4);
    ctx.cr6.compare<uint32_t>(node, owner.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    return true;
  }

  void WriteGlyphValue() const {
    const auto span = fable2_ui_text_layout_glyph_span(base, ctx.r31.u32, ctx.r11.u32);
    ctx.r8.u64 = span.start;
    ctx.r10.u64 = span.span;
    ctx.r9.u64 = span.elapsed;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
    ctx.fpscr.disableFlushMode();
    if (!ctx.cr6.lt) {
      ctx.f0.f64 = fable2_ui_text_layout_glyph_value(base, ctx.r11.u32, ctx.r29.u32);
      return;
    }
    ctx.r9.u64 = ctx.r9.u32;
    const auto value = fable2_ui_text_layout_measure_glyph(
        base, ctx.r11.u32, ctx.r29.u32, ctx.r1.u32 + 80, ctx.r10.u32, ctx.r9.u32);
    ctx.f13.f64 = value.end;
    ctx.f12.u64 = ctx.r10.u64;
    ctx.f11.u64 = ctx.r9.u64;
    ctx.f9.f64 = value.metrics.span_wide;
    ctx.f10.f64 = value.metrics.elapsed_wide;
    ctx.f6.f64 = value.metrics.span;
    ctx.f7.f64 = value.metrics.delta;
    ctx.f8.f64 = value.metrics.elapsed;
    ctx.f5.f64 = value.metrics.progress;
    ctx.f0.f64 = value.metrics.position;
  }

  void GlyphMetric(bool bounds, uint32_t save, uint32_t resume) const {
    Enter(bounds ? __savegprlr_28 : __savegprlr_29, save, 128);
    Set(ctx.r1.u32, 156, ctx.r4.u32);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r31.u64 + 84;
    ctx.r5.u64 = ctx.r1.u64 + 156;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    if (bounds) ctx.r28.u64 = ctx.r6.u64;
    Call(ProcessAndProcessAndProcess2513_82C10608, resume);
    ctx.r10.u64 = Field(ctx.r1.u32, 80);
    ctx.r9.u64 = Field(ctx.r31.u32, 88);
    RequireOwner(ctx.r10.u32, ctx.r30.u32);
    ctx.r11.u64 = Field(ctx.r1.u32, 84);
    const bool found = CursorHasNode(ctx.r9.u32, ctx.r10, ctx.r11.u32);
    if (found) {
      if (bounds) {
        ctx.fpscr.disableFlushMode();
        const auto values = fable2_ui_text_layout_glyph_range(
            base, ctx.r11.u32, ctx.r29.u32, ctx.r28.u32);
        ctx.f0.f64 = values.first;
        ctx.f13.f64 = values.last;
      } else {
        WriteGlyphValue();
      }
    }
    ctx.r3.u64 = found;
    Leave(bounds ? __restgprlr_28 : __restgprlr_29, 128);
  }

  void Forward(PPCFunc* call) const {
    ctx.r3.u64 = Field(ctx.r3.u32, 8);
    call(ctx, base);
  }

  bool FindMaterial(uint64_t tree, uint32_t key, uint32_t resume, PPCRegister& owner,
                    PPCRegister& node) const {
    ctx.r11.u64 = key;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = tree;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Set(ctx.r1.u32, 80, ctx.r11.u32);
    Call(FindTreeLeaf_825CB448, resume);
    owner.u64 = Field(ctx.r1.u32, 88);
    ctx.r9.u64 = Field(static_cast<uint32_t>(tree), 4);
    RequireOwner(owner.u32, static_cast<uint32_t>(tree));
    node.u64 = Field(ctx.r1.u32, 92);
    if (!CursorHasNode(ctx.r9.u32, owner, node.u32)) return false;
    ctx.r4.u64 = Field(node.u32, 16);
    Compare(ctx.r4.u32);
    if (ctx.cr6.eq) return false;
    ctx.cr6.compare<uint32_t>(node.u32, owner.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    return true;
  }

  bool HasStyleRequest() const {
    ctx.r11.u64 = Field(ctx.r29.u32, 0);
    ctx.r10.u64 = ctx.r11.u32 & 4;
    Compare(ctx.r10.u32);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess2478_82C10498, 0x82C10944);
      ctx.r11.u64 = ctx.r3.u8;
      Compare(ctx.r11.u32);
      if (ctx.cr6.eq) return false;
    }
    ctx.r11.u64 = Field(ctx.r29.u32, 0);
    ctx.r10.u64 = ctx.r11.u32 & 4;
    Compare(ctx.r10.u32);
    return !ctx.cr6.eq;
  }

  void ResolveStyle() const {
    Enter(__savegprlr_27, 0x82C10910, 144);
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r7.u64;
    if (HasStyleRequest() &&
        FindMaterial(ctx.r30.u64, Field(ctx.r29.u32, 12), 0x82C10978, ctx.r10, ctx.r11)) {
      Set(ctx.r27.u32, 0, ctx.r4.u32);
      ctx.r7.u64 = ctx.r29.u64;
      ctx.r6.u64 = ctx.r28.u64;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1991_82C0F998, 0x82C109EC);
    } else {
      ClearOut(ctx.r31.u32);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_27, 144);
  }

  void ResolveFallback() const {
    Enter(__savegprlr_27, 0x82C10A18, 144);
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r30.u64 + 12;
    ctx.r27.u64 = ctx.r5.u64;
    if (FindMaterial(ctx.r31.u64, Field(ctx.r28.u32, 16), 0x82C10A48, ctx.r11, ctx.r10)) {
      ctx.r7.u64 = ctx.r28.u64;
      ctx.r6.u64 = ctx.r27.u64;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndProcessAndProcess1991_82C0F998, 0x82C10AB8);
    } else {
      ClearOut(ctx.r29.u32);
    }
    ctx.r3.u64 = ctx.r29.u64;
    Leave(__restgprlr_27, 144);
  }

  void BuildWithFallback() const {
    Enter(__savegprlr_29, 0x82C10AE8, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r6.u64 = Field(ctx.r31.u32, 12);
    Compare(ctx.r6.u32);
    if (ctx.cr6.eq) {
      ClearOut(ctx.r30.u32);
    } else {
      ctx.r7.u64 = ctx.r29.u64;
      ctx.r4.u64 = Field(ctx.r31.u32, 4);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r5.u64 = Field(ctx.r31.u32, 8);
      Call(ProcessAndProcessAndProcess1991_82C0F998, 0x82C10B2C);
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
      ctx.r3.u64 = ctx.r30.u64;
      Compare(ctx.r11.u32);
      const bool built = !ctx.cr6.eq;
      if (built) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndProcessAndProcess1881_82C0B7F8, 0x82C10B44);
      } else {
        ctx.r6.u64 = ctx.r29.u64;
        ctx.r5.u64 = Field(ctx.r31.u32, 12);
        ctx.r4.u64 = Field(ctx.r31.u32, 8);
        Call(sub_82C10A10, 0x82C10B68);
      }
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndVcallAndClear3_822ADE08, built ? 0x82C10B4C : 0x82C10B70);
      ctx.r3.u64 = ctx.r30.u64;
    }
    Leave(__restgprlr_29, 128);
  }

  bool AdvanceMember(PPCRegister& current, uint32_t list, uint32_t link) const {
    const auto next = fable2_ui_text_resources_next(base, current.u32, list, link);
    ctx.r11.u64 = next.owner;
    ctx.cr6.compare<uint32_t>(next.owner, list, ctx.xer);
    if (!ctx.cr6.eq) return false;
    ctx.r11.u64 = next.next;
    Compare(next.next);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = next.next_owner;
      ctx.cr6.compare<uint32_t>(next.next_owner, list, ctx.xer);
      if (!ctx.cr6.eq) return false;
    }
    current.u64 = ctx.r11.u64;
    Compare(ctx.r11.u32);
    return !ctx.cr6.eq;
  }

  void UpdateStyleCount() const {
    ctx.r11.u64 = Field(ctx.r31.u32, 0);
    Compare(ctx.r11.u32);
    if (ctx.cr6.eq) return;
    ctx.r11.u64 = Field(ctx.r1.u32, 84);
    Compare(ctx.r11.u32);
    if (ctx.cr6.eq) return;
    ctx.r10.u64 = Field(ctx.r29.u32, 72);
    ctx.r31.u64 = Field(ctx.r11.u32, 4);
    Compare(ctx.r31.u32);
    Set(ctx.r1.u32, 84, ctx.r10.u32);
    if (ctx.cr6.eq) return;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r3.u64 = ctx.r31.u64;
    Call(BinarySearch_82C0BC08, 0x82C10C8C);
    const auto result = fable2_ui_text_assembly_result(
        base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r10.u64 = result.status;
    Compare(result.status);
    if (ctx.cr6.eq) return;
    ctx.r10.u64 = result.offset;
    ctx.r11.u64 = result.record;
    Compare(result.record);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = fable2_ui_text_lifetime_query_tally(base, result.record, true).updated;
    }
  }

  void RefreshStyles() const {
    Enter(__savegprlr_26, 0x82C10B98, 160);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r28.u64 = 0;
    ctx.r26.u64 = ctx.r27.u64 + 52;
    ctx.r29.u64 = Field(ctx.r27.u32, 52);
    Compare(ctx.r29.u32);
    while (!ctx.cr6.eq) {
      Set(ctx.r1.u32, 84, 0);
      ctx.r7.u64 = ctx.r1.u64 + 84;
      ctx.r6.u64 = ctx.r29.u64 + 4;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(ProcessAndProcessAndProcess2479_82C10908, 0x82C10BD0);
      ctx.r31.u64 = ctx.r29.u64 + 76;
      ctx.r30.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r31.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = Field(ctx.r30.u32, 4);
        Retain(ctx.r11.u32, 0x82C10C00);
        Release(Field(ctx.r31.u32, 4), 0x82C10C1C);
        const auto pair = fable2_ui_text_layout_assign_pair(base, ctx.r31.u32, ctx.r30.u32);
        ctx.r11.u64 = pair.second;
        ctx.r10.u64 = pair.first;
      }
      ReleaseOwnedPair(ctx.r1.u32 + 88, 0x82C10C48);
      UpdateStyleCount();
      if (!AdvanceMember(ctx.r29, ctx.r26.u32, 96)) break;
    }
    Byte(ctx.r27.u32, 785, 0);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = 0;
    Call(ByteValueCheck_82CBC678, 0x82C10CF8);
    Leave(__restgprlr_26, 160);
  }

  void StartTree(uint64_t tree, PPCRegister& current) const {
    ctx.r11.u64 = tree;
    current.u64 = fable2_ui_text_registry_begin(
        base, static_cast<uint32_t>(tree), ctx.r1.u32 + 80, false).node;
  }

  void StepTree(PPCRegister& current, uint32_t resume) const {
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndValidateAndProcess3_8273F9D8, resume);
    current.u64 = Field(ctx.r1.u32, 84);
    ctx.r11.u64 = Field(ctx.r1.u32, 80);
  }

  bool VisitTree(uint32_t tree, PPCRegister& sentinel, uint32_t current) const {
    sentinel.u64 = Field(tree, 4);
    RequireOwner(ctx.r11.u32, tree);
    return CursorHasNode(sentinel.u32, ctx.r11, current);
  }

  void UpdateRendererList(uint64_t document, uint64_t item, uint32_t resume) const {
    ctx.r4.u64 = document;
    ctx.r3.u64 = item;
    Call(ProcessAndProcessAndProcess682_82C0EBF8, resume);
    ctx.r4.u64 = document;
    ctx.r3.u64 = item;
    Call(ProcessAndProcessAndProcess681_82C0DD48, resume + 12);
  }

  void ClearChildRendererList() const {
    ctx.r29.u64 = Field(ctx.r10.u32, 16);
    ctx.r30.u64 = ctx.r29.u64 + 20;
    ctx.r31.u64 = Field(ctx.r29.u32, 20);
    Compare(ctx.r31.u32);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(0, 0x82C0FC9C);
      ctx.r9.u64 = ctx.r3.u8;
      Compare(ctx.r9.u32);
      if (ctx.cr6.eq) {
        ctx.r5.u64 = 0;
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64;
        Invoke(32, 0x82C0FCC4);
      }
      const auto next = fable2_ui_text_resources_next(base, ctx.r31.u32, ctx.r30.u32, 56);
      ctx.r11.u64 = next.owner;
      ctx.cr6.compare<uint32_t>(next.owner, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) break;
      ctx.r31.u64 = next.next;
      Compare(next.next);
      if (ctx.cr6.eq) break;
      ctx.r11.u64 = next.next_owner;
      ctx.cr6.compare<uint32_t>(next.next_owner, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) break;
      Compare(ctx.r31.u32);
    }
    ctx.r11.u64 = Field(ctx.r30.u32, 0);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      UpdateRendererList(ctx.r27.u64, ctx.r29.u64, 0x82C0FD08);
      ctx.r11.u64 = Field(ctx.r30.u32, 0);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    }
  }

  void BeginLayout() const {
    Enter(__savegprlr_27, 0x82C0FB80, 144);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r11.u64 = 1;
    Byte(ctx.r27.u32, 785, 1);
    Call(sub_82C0E320, 0x82C0FB94);
    ctx.r29.u64 = ctx.r27.u64 + 52;
    ctx.r30.u64 = Field(ctx.r27.u32, 52);
    Compare(ctx.r30.u32);
    if (!ctx.cr6.eq) ctx.r28.u64 = 0;
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = Field(ctx.r30.u32, 76);
      ctx.r31.u64 = ctx.r30.u64 + 76;
      Compare(ctx.r3.u32);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = 0;
        ctx.r4.u64 = 0;
        Invoke(32, 0x82C0FBD0);
        ReleaseOwnedPair(ctx.r31.u32, 0x82C0FBEC);
      }
      if (!AdvanceMember(ctx.r30, ctx.r29.u32, 96)) break;
    }
    StartTree(ctx.r27.u64, ctx.r10);
    while (VisitTree(ctx.r27.u32, ctx.r9, ctx.r10.u32)) {
      ClearChildRendererList();
      StepTree(ctx.r10, 0x82C0FD28);
    }
    Leave(__restgprlr_27, 144);
  }

  void RedirectTree(uint32_t offset, uint32_t resume) const {
    ctx.r31.u64 = ctx.r30.u64 + offset;
    StartTree(ctx.r31.u64, ctx.r10);
    while (VisitTree(ctx.r31.u32, ctx.r9, ctx.r10.u32)) {
      ctx.r9.u64 = Field(ctx.r10.u32, 16);
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r27.u32, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        Set(ctx.r10.u32, 16, ctx.r26.u32);
      }
      StepTree(ctx.r10, resume);
    }
  }

  void MoveMembers(uint32_t field, uint32_t link, PPCFunc* remove, uint32_t resume) const {
    ctx.r31.u64 = Field(ctx.r27.u32, field);
    ctx.r29.u64 = ctx.r27.u64 + field;
    Compare(ctx.r31.u32);
    if (!ctx.cr6.eq) ctx.r30.u64 = ctx.r26.u64 + field;
    while (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(remove, resume);
      ctx.r11.u64 = ctx.r31.u64 + link;
      const auto added = fable2_ui_text_layout_append(base, ctx.r30.u32, ctx.r31.u32, link);
      ctx.r10.u64 = added.tested;
      if (added.existing) ctx.r9.u64 = added.tail;
      ctx.r31.u64 = Field(ctx.r29.u32, 0);
      Compare(ctx.r31.u32);
    }
  }

  void MoveLayout() const {
    Enter(__savegprlr_26, 0x82C0FD48, 144);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r5.u64;
    Compare(ctx.r27.u32);
    if (!ctx.cr6.eq) Compare(ctx.r26.u32);
    const bool valid = !ctx.cr6.eq;
    if (valid) {
      ctx.r10.u64 = Field(ctx.r30.u32, 52);
      ctx.r9.u64 = ctx.r30.u64 + 52;
      ctx.r28.u64 = 0;
      Compare(ctx.r10.u32);
      if (!ctx.cr6.eq) {
        ctx.r8.u64 = fable2_ui_text_layout_redirect(base, ctx.r9.u32, ctx.r27.u32, ctx.r26.u32);
      }
      RedirectTree(12, 0x82C0FE38);
      RedirectTree(24, 0x82C0FEBC);
      MoveMembers(20, 56, sub_82C0B8C0, 0x82C0FEE8);
      MoveMembers(12, 4, ProcessAndProcessAndProcess1817_82C55338, 0x82C0FF74);
    }
    ctx.r3.u64 = valid;
    Leave(__restgprlr_26, 144);
  }

  void RefreshLinkedContainers() const {
    ctx.r30.u64 = ctx.r28.u64 + 60;
    ctx.r27.u64 = 0;
    ctx.r31.u64 = Field(ctx.r28.u32, 60);
    Compare(ctx.r31.u32);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess961_82C0D488, 0x82C10060);
      const auto next = fable2_ui_text_resources_next(base, ctx.r31.u32, ctx.r30.u32, 16);
      ctx.r11.u64 = next.owner;
      ctx.cr6.compare<uint32_t>(next.owner, ctx.r30.u32, ctx.xer);
      ctx.r31.u64 = next.next;
      if (next.next) {
        ctx.r11.u64 = next.next_owner;
        if (next.next_owner != ctx.r30.u32) ctx.r31.u64 = 0;
      }
      Compare(ctx.r31.u32);
    }
  }

  uint32_t NextLayoutItem() const {
    const auto next = fable2_ui_text_resources_next(base, ctx.r31.u32, ctx.r26.u32, 96);
    ctx.r11.u64 = next.owner;
    ctx.cr6.compare<uint32_t>(next.owner, ctx.r26.u32, ctx.xer);
    if (!ctx.cr6.eq) return 0;
    ctx.r11.u64 = next.next;
    Compare(next.next);
    if (ctx.cr6.eq) return 0;
    ctx.r10.u64 = next.next_owner;
    ctx.cr6.compare<uint32_t>(next.next_owner, ctx.r26.u32, ctx.xer);
    return ctx.cr6.eq ? next.next : 0;
  }

  void UpdateLayoutItem() const {
    ctx.r3.u64 = Field(ctx.r31.u32, 76);
    ctx.r30.u64 = ctx.r31.u64 + 76;
    Compare(ctx.r3.u32);
    uint8_t dirty = 0;
    if (!ctx.cr6.eq) {
      Invoke(0, 0x82C100FC);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.r8.u64 = std::countl_zero(ctx.r9.u32);
      ctx.r7.u64 = ctx.r8.u64 >> 5;
      dirty = ctx.r7.u8;
    }
    Byte(ctx.r31.u32, 168, dirty);
    ctx.r11.u64 = Field(ctx.r31.u32, 132);
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) {
      const auto binding = fable2_ui_text_layout_mirror_binding(base, ctx.r11.u32, ctx.r31.u32);
      ctx.r10.u64 = binding.dirty;
      ctx.r9.u64 = binding.first_owner;
      ctx.r8.u64 = binding.primary;
      ctx.r7.u64 = binding.second_owner;
      ctx.r6.u64 = binding.secondary;
    }
    ctx.r3.u64 = ctx.r31.u64;
    Invoke(16, 0x82C1014C);
    ctx.r9.u64 = ctx.r3.u8;
    Compare(ctx.r9.u32);
    if (!ctx.cr6.eq) return;
    ctx.r11.u64 = Field(ctx.r31.u32, 116);
    Compare(ctx.r11.u32);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r26.u64;
      Call(ProcessAndProcessAndProcess2505_82C0B9C8, 0x82C101D8);
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(40, 0x82C101EC);
      return;
    }
    ctx.r11.u64 = Field(ctx.r30.u32, 0);
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) ReleaseOwnedPair(ctx.r30.u32, 0x82C1018C);
    ctx.r30.u64 = Field(ctx.r31.u32, 132);
    Compare(ctx.r30.u32);
    if (!ctx.cr6.eq) {
      ReleaseOwnedPair(ctx.r30.u32, 0x82C101BC);
      Set(ctx.r31.u32, 132, 0);
    }
  }

  void FinishLayout() const {
    Enter(__savegprlr_26, 0x82C10000, 224);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r11.u64 = Byte(ctx.r28.u32, 785);
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) {
      Leave(__restgprlr_26, 224);
      return;
    }
    ctx.r11.u64 = 624;
    ctx.r10.u64 = 608;
    ctx.r9.u64 = 592;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_text_layout_vectors(
        base, ctx.r28.u32, ctx.v1.u8, ctx.v2.u8, ctx.v3.u8);
    Call(ProcessAndProcessAndProcess1555_82BFFC68, 0x82C10034);
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessAndProcessAndProcess1562_82C0B6A8, 0x82C1003C);
    ctx.r3.u64 = ctx.r28.u64 + 572;
    Call(ProcessAndProcessAndProcess869_82C0CDC8, 0x82C10044);
    RefreshLinkedContainers();
    ctx.r31.u64 = Field(ctx.r28.u32, 52);
    ctx.r26.u64 = ctx.r28.u64 + 52;
    Compare(ctx.r31.u32);
    while (!ctx.cr6.eq) {
      ctx.r29.u64 = NextLayoutItem();
      UpdateLayoutItem();
      ctx.r31.u64 = ctx.r29.u64;
      Compare(ctx.r29.u32);
    }
    StartTree(ctx.r28.u64, ctx.r9);
    while (VisitTree(ctx.r28.u32, ctx.r10, ctx.r9.u32)) {
      ctx.r31.u64 = Field(ctx.r9.u32, 16);
      UpdateRendererList(ctx.r28.u64, ctx.r31.u64, 0x82C10258);
      StepTree(ctx.r9, 0x82C1026C);
    }
    ctx.r11.u64 = Byte(ctx.r28.u32, 784);
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r26.u32, 0);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = Field(ctx.r28.u32, 8);
        Compare(ctx.r11.u32);
        if (ctx.cr6.eq) {
          ctx.r3.u64 = ctx.r28.u64 + 652;
          Call(ProcessEvent_Thunk_8223E950, 0x82C102A4);
        }
      }
    }
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess1549_82BFCB68, 0x82C102AC);
    ctx.r10.u64 = Field(ctx.r1.u32, 100);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r11.u64 = fable2_ui_text_layout_advance_frame(base, ctx.r28.u32, ctx.r10.u32);
    Call(ProcessAndProcessAndProcess1550_82BFCBD8, 0x82C102C4);
    Leave(__restgprlr_26, 224);
  }

  void ApplyScale(uint32_t flag, uint32_t field, uint32_t slot, uint32_t resume) const {
    ctx.r11.u64 = ctx.r26.u32 & flag;
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      ctx.f1.f64 = fable2_ui_expand_float(Field(ctx.r30.u32, field));
      ctx.r5.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(slot, resume);
    }
  }

  void PublishLayout() const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(ProcessAndProcessAndProcess1955_821D4F80, 0x82C10DF8);
    ctx.r29.u64 = Field(ctx.r1.u32, 80);
    ctx.r4.u64 = ctx.r1.u64 + 88;
    ctx.r3.u64 = ctx.r31.u64 + 76;
    Set(ctx.r31.u32, 128, ctx.r29.u32);
    Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C10E0C);
    ApplyScale(0x40, 48, 8, 0x82C10E34);
    ApplyScale(0x80, 52, 12, 0x82C10E5C);
    Compare(ctx.r29.u32);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r4.u64 = Field(ctx.r31.u32, 72);
      Call(ProcessAndProcessAndProcess2476_82C0DF28, 0x82C10E70);
    }
    ctx.r30.u64 = ctx.r31.u64 + 108;
    ctx.r29.u64 = ctx.r27.u64 + 72;
    Compare(ctx.r30.u32);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Invoke(0, 0x82C10E94);
    }
    Release(Field(ctx.r29.u32, 4), 0x82C10EB0);
    fable2_ui_text_lifetime_attach_event(base, ctx.r29.u32, ctx.r31.u32, ctx.r30.u32);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r25.u64 + 52;
    Call(ProcessAndProcessAndProcess2474_82C0B958, 0x82C10EC4);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r24.u64;
    Call(ProcessAndProcessAndProcess367_82C00760, 0x82C10ED4);
  }

  void CreateLayout() const {
    Enter(__savegprlr_23, 0x82C10D08, 176);
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r28.u64 = 0;
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r25.u64 = ctx.r4.u64;
    Set(ctx.r1.u32, 80, 0);
    ctx.r26.u64 = Field(ctx.r30.u32, 0);
    ctx.xer.ca = ctx.r31.u32 > UINT32_MAX - 4u;
    ctx.r23.u64 = ctx.r31.u64 + 4;
    ctx.cr0.compare<int32_t>(ctx.r23.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r23.u64;
      Invoke(0, 0x82C10D44);
    }
    ctx.r3.u64 = 176;
    fable2_ui_text_lifetime_attach_event(base, ctx.r1.u32 + 88, ctx.r31.u32, ctx.r23.u32);
    Call(Allocate_OrDbgBreak_8221F388, 0x82C10D54);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      Call(ProcessAndProcessAndProcess2475_82C0CEC8, 0x82C10D60);
      ctx.r31.u64 = ctx.r3.u64;
    } else {
      ctx.r31.u64 = 0;
    }
    ctx.r29.u64 = ctx.r31.u64 + 120;
    ctx.r4.u64 = ctx.r1.u64 + 88;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C10D7C);
    ctx.r11.u64 = Field(ctx.r30.u32, 8);
    ctx.r7.u64 = ctx.r1.u64 + 80;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r25.u64;
    Set(ctx.r31.u32, 72, ctx.r11.u32);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ProcessAndProcessAndProcess2479_82C10908, 0x82C10D9C);
    ctx.r27.u64 = Field(ctx.r1.u32, 88);
    Compare(ctx.r27.u32);
    if (ctx.cr6.eq) {
      ReleaseOwnedPair(ctx.r29.u32, 0x82C10DC4);
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(40, 0x82C10DE0);
      fable2_ui_text_buffer_clear_pair(base, ctx.r24.u32, false);
    } else {
      PublishLayout();
    }
    Release(Field(ctx.r1.u32, 92), 0x82C10EF0);
    Compare(ctx.r23.u32);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r23.u64;
      Invoke(4, 0x82C10F0C);
    }
    ctx.r3.u64 = ctx.r24.u64;
    Leave(__restgprlr_23, 176);
  }

  void CopyLayout() const {
    Enter(__savegprlr_28, 0x82C10F20, 208);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = Field(ctx.r30.u32, 52);
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) {
      ctx.r28.u64 = Field(ctx.r11.u32, 52);
      Compare(ctx.r28.u32);
    }
    if (ctx.cr6.eq) {
      ClearOut(ctx.r31.u32);
      ctx.r3.u64 = ctx.r31.u64;
      Leave(__restgprlr_28, 208);
      return;
    }
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess2060_82C0B288, 0x82C10F68);
    ctx.r29.u64 = ctx.r30.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    fable2_ui_text_resources_read_vector(base, ctx.r29.u32, ctx.v1.u8);
    Call(ProcessAndProcessAndProcess2470_82BFC910, 0x82C10F78);
    ctx.r6.u64 = ctx.r1.u64 + 96;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndProcessAndProcess2480_82C10D00, 0x82C10F8C);
    ctx.r28.u64 = Field(ctx.r1.u32, 80);
    Compare(ctx.r28.u32);
    if (ctx.cr6.eq) {
      ClearOut(ctx.r31.u32);
    } else {
      ctx.r11.u64 = 144;
      ctx.r3.u64 = Field(ctx.r28.u32, 76);
      fable2_ui_text_resources_read_vector(base, ctx.r29.u32, ctx.v1.u8);
      Compare(ctx.r3.u32);
      fable2_ui_text_resources_write_vector(base, ctx.r28.u32 + 144, ctx.v1.u8);
      if (!ctx.cr6.eq) Invoke(44, 0x82C10FD0);
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r30.u64 + 28;
      Call(ProcessAndProcessAndProcess2477_82C0E388, 0x82C10FDC);
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1881_82C0B7F8, 0x82C10FE8);
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndVcallAndClear3_822ADE08, 0x82C10FF0);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess1802_82289530, 0x82C10FF8);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 208);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)          \
  extern "C" REX_FUNC(symbol) {                            \
    if (fable2::functrace::enabled()) {                     \
      __imp__##symbol(ctx, base);                          \
      return;                                             \
    }                                                     \
    TextLayoutCall{{ctx, base}}.operation(__VA_ARGS__);     \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextLayout.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
