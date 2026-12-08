#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiWidgetNodes.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(StringCopyN_822CD828);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(FloatToIntProcess_82284810);

namespace {

constexpr int64_t kWidgetLabels = -2112880640;

struct WidgetNode { uint32_t address; uint64_t next; };
struct NodeBinding { uint64_t cursor; uint32_t word, kind; };
struct WidgetRow { uint64_t address, count; uint32_t offset, buffer; uint64_t context; uint32_t compared; };
struct WidgetRowState { uint64_t scratch[8]; uint32_t tag; bool carry; };
struct BlobSize { uint32_t flags, units, tail, header, combined, bytes; };
struct BlobRewrite {
  uint64_t cursor, offset, last;
  uint32_t iterations, count, flags;
  uint32_t original_flags;
};
struct SelectionUpdate { uint8_t previous, flags; };

extern "C" {
WidgetNode fable2_ui_create_widget_node(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t, bool);
uint32_t fable2_ui_widget_previous_node(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint64_t fable2_ui_publish_widget_node(uint8_t*, uint32_t, uint32_t, bool);
NodeBinding fable2_ui_node_binding(uint8_t*, uint32_t, uint64_t);
uint16_t fable2_ui_begin_node_binding(uint8_t*, uint32_t);
void fable2_ui_restore_node_binding(uint8_t*, uint32_t, uint16_t);
WidgetRow fable2_ui_reserve_widget_row(uint8_t*, uint32_t, uint32_t);
WidgetRowState fable2_ui_finish_widget_row(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
BlobSize fable2_ui_widget_blob_size(uint8_t*, uint32_t);
void fable2_ui_widget_blob_header(uint8_t*, uint32_t, uint32_t);
BlobRewrite fable2_ui_rebase_widget_blob(uint8_t*, uint64_t, uint64_t);
SelectionUpdate fable2_ui_assign_widget_selection(uint8_t*, uint32_t, uint8_t);
}

struct WidgetNodeCall : fable2::ui::GuestFrame {
  void Invoke(uint64_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void VCall(uint32_t slot, uint32_t resume, PPCRegister& vtable, PPCRegister& method) const {
    vtable.u64 = REX_LOAD_U32(ctx.r3.u32);
    method.u64 = REX_LOAD_U32(vtable.u32 + slot);
    Invoke(method.u64, resume);
  }

  void Construct(bool expanded) const {
    ctx.r30.u64 = ctx.r3.u64;
    if (expanded) ctx.r29.u64 = ctx.r8.u64;
    const auto node =
        fable2_ui_create_widget_node(base, ctx.r30.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32,
                                     ctx.r8.u8, expanded);
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r31.u64 = node.address;
    ctx.r9.u64 = node.next;
    ctx.r6.u64 = ctx.r7.u64;
    ctx.r5.u64 = 8192;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    VCall(80, expanded ? 0x82BAD170 : 0x82BAD054, ctx.r11, ctx.r10);
    if (expanded) {
      ctx.r6.u64 = ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r30.u64;
      VCall(80, 0x82BAD190, ctx.r9, ctx.r8);
    }
    ctx.r4.u64 = fable2_ui_widget_previous_node(
        base, ctx.r30.u32, ctx.r31.u32, ctx.r29.u32, expanded);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = 1;
      ctx.r5.u64 = 8;
      ctx.r3.u64 = ctx.r30.u64;
      VCall(80, expanded ? 0x82BAD1BC : 0x82BAD07C, ctx.r11, ctx.r10);
    }
    ctx.r11.u64 = fable2_ui_publish_widget_node(base, ctx.r30.u32, ctx.r31.u32, expanded);
    ctx.r3.u64 = ctx.r31.u64;
  }

  void ConstructSmall() const {
    EnterInline(112, true);
    Construct(false);
    LeaveInline(112, true);
  }

  void ConstructExpanded() const {
    Enter(__savegprlr_29, 0x82BAD0B0, 112);
    Construct(true);
    Leave(__restgprlr_29, 112);
  }

  void DispatchNodeBindings() const {
    Enter(__savegprlr_26, 0x82BAD5B8, 144);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r28.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 31);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r29.u64 = ctx.r31.u64 + 32;
      do {
        const auto binding = fable2_ui_node_binding(base, ctx.r31.u32, ctx.r29.u64);
        ctx.r30.u64 = binding.cursor;
        ctx.r11.u64 = binding.word;
        ctx.r10.u64 = binding.kind;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 20, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
          VCall(60, 0x82BAD614, ctx.r11, ctx.r10);
          ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
          VCall(16, 0x82BAD628, ctx.r9, ctx.r8);
          ctx.r26.u64 = fable2_ui_begin_node_binding(base, ctx.r31.u32);
          ctx.r6.u64 = ctx.r3.u64;
          ctx.r7.u64 = (ctx.r26.u64 << 32) | (ctx.r26.u32 & ~0x40u);
          ctx.r4.u64 = ctx.r31.u64;
          ctx.r3.u64 = ctx.r27.u64;
          ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
          ctx.r5.u64 = ctx.r10.u32 >> 5;
          VCall(72, 0x82BAD65C, ctx.r11, ctx.r9);
          fable2_ui_restore_node_binding(base, ctx.r31.u32, ctx.r26.u16);
        }
        ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 31);
        ++ctx.r28.u64;
        ctx.r29.u64 += 8;
        ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    Leave(__restgprlr_26, 144);
  }

  void AppendWidgetRow() const {
    Enter(__savegprlr_26, 0x82BAD8B0, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r27.u64 = ctx.r7.u64;
    ctx.r26.u64 = ctx.r8.u64;
    ctx.r3.u64 = uint64_t(REX_LOAD_U32(ctx.r31.u32 + 32)) + 76;
    VCall(4, 0x82BAD8E0, ctx.r11, ctx.r10);

    const auto row = fable2_ui_reserve_widget_row(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = row.context;
    ctx.r9.u64 = row.buffer;
    ctx.r8.u64 = row.offset;
    ctx.r7.u64 = row.count;
    ctx.r30.u64 = row.address;
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(row.compared, 0, ctx.xer);
    ctx.r5.u64 = 16;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(StringCopyN_822CD828, 0x82BAD960);

    const auto finished = fable2_ui_finish_widget_row(
        base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32, ctx.r27.u32, ctx.r26.u32);
    ctx.r3.u64 = finished.scratch[0];
    ctx.r4.u64 = finished.scratch[1];
    ctx.r5.u64 = finished.scratch[2];
    ctx.r6.u64 = finished.scratch[3];
    ctx.r7.u64 = finished.scratch[4];
    ctx.r8.u64 = finished.scratch[5];
    ctx.r9.u64 = finished.scratch[6];
    ctx.r10.u64 = finished.scratch[7];
    ctx.r11.u64 = finished.tag;
    ctx.xer.ca = finished.carry;
    Leave(__restgprlr_26, 144);
  }

  void CopyWidgetBlob() const {
    Enter(__savegprlr_26, 0x82BAE198, 144);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r9.s64 = ctx.r7.s64 = kWidgetLabels;
    ctx.r28.s64 = kWidgetLabels - 12328;
    ctx.r26.s64 = kWidgetLabels - 12480;
    const auto size = fable2_ui_widget_blob_size(base, ctx.r27.u32);
    ctx.r8.u64 = size.flags;
    ctx.r10.u64 = size.tail;
    ctx.r6.u64 = size.units;
    ctx.r11.u64 = size.header;
    ctx.r5.u64 = size.combined;
    ctx.r30.u64 = size.bytes;
    ctx.r31.u64 = ctx.r30.u64 + 8;
    Call(GetSingleton_82BA8718, 0x82BAE1DC);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 572;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BAE1F0);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r27.u64;
    fable2_ui_widget_blob_header(base, ctx.r28.u32, ctx.r31.u32);
    ctx.r31.u64 = ctx.r28.u64 + 8;
    ctx.r3.u64 = ctx.r31.u64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BAE214);
    ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 14);
    ctx.r10.u64 = ctx.r11.u32 & ~1u;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
      ctx.r5.u64 = 4;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
      VCall(76, 0x82BAE240, ctx.r11, ctx.r10);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
        ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32);
        VCall(44, 0x82BAE264, ctx.r11, ctx.r10);
        ctx.r4.u64 = ctx.r30.u64;
        VCall(20, 0x82BAE278, ctx.r9, ctx.r8);
        const auto rewrite = fable2_ui_rebase_widget_blob(base, ctx.r31.u64, ctx.r3.u64);
        ctx.r4.u64 = rewrite.offset;
        ctx.r11.u64 = rewrite.cursor;
        ctx.r7.u64 = rewrite.last;
        ctx.r6.u64 = rewrite.original_flags;
        ctx.r5.u64 = rewrite.original_flags & ~1u;
        ctx.r9.u64 = rewrite.iterations;
        if (rewrite.iterations != 0) {
          ctx.r10.u64 = rewrite.flags;
          ctx.r8.u64 = rewrite.count;
        }
        ctx.cr6.compare<int32_t>(ctx.r9.s32, rewrite.count, ctx.xer);
      }
    }
    ctx.r3.u64 = ctx.r28.u64;
    Leave(__restgprlr_26, 144);
  }

  void LoadSelectionOwner() const { ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 - 72); }

  void ApplySelection() const {
    ctx.r11.u64 = ctx.r29.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      LoadSelectionOwner();
      VCall(116, 0x82BAF5A8, ctx.r11, ctx.r10);
      ctx.r4.u64 = ctx.r1.u64 + 172;
      ctx.r3.u64 += 192;
      Call(FloatToIntProcess_82284810, 0x82BAF5B4);
    }
    LoadSelectionOwner();
    ctx.r27.u64 = REX_LOAD_U16(ctx.r31.u32 + 40);
    VCall(40, 0x82BAF5CC, ctx.r11, ctx.r10);
    ctx.r29.u64 = ctx.r27.u64 + ctx.r28.u64;
    ctx.r4.u64 = ctx.r29.u64;
    VCall(4, 0x82BAF5E4, ctx.r9, ctx.r8);

    LoadSelectionOwner();
    VCall(40, 0x82BAF5F8, ctx.r7, ctx.r6);
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r4.u64 = ctx.r26.u64;
    VCall(8, 0x82BAF610, ctx.r11, ctx.r10);
    LoadSelectionOwner();
    VCall(40, 0x82BAF624, ctx.r9, ctx.r8);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r26.u64;
    VCall(8, 0x82BAF63C, ctx.r7, ctx.r6);

    const auto changed = fable2_ui_assign_widget_selection(base, ctx.r31.u32, ctx.r28.u8);
    ctx.r4.u64 = changed.previous;
    ctx.r11.u64 = changed.flags;
    LoadSelectionOwner();
    VCall(116, 0x82BAF678, ctx.r10, ctx.r9);
    ctx.r4.u64 = ctx.r1.u64 + 172;
    ctx.r3.u64 += 240;
    Call(FloatToIntProcess_82284810, 0x82BAF684);
  }

  void AssignSelection() const {
    Enter(__savegprlr_26, 0x82BAF548, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    REX_STORE_U32(ctx.r1.u32 + 172, ctx.r26.u32);
    ctx.r29.u64 = ctx.r6.u64;
    VCall(4, 0x82BAF570, ctx.r11, ctx.r10);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 1, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 42);
      ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r11.s32, ctx.xer);
    }
    if (ctx.r28.s32 >= 1 && ctx.cr6.lt) {
      ApplySelection();
    } else {
      ctx.r11.s64 = -2093940736;
      ctx.r10.s64 = kWidgetLabels;
      ctx.r3.u64 = 2;
      ctx.r4.s64 = kWidgetLabels - 11700;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
      Invoke(ctx.r9.u64, 0x82BAF6A8);
    }
    Leave(__restgprlr_26, 144);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)      \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                  \
      return;                                     \
    }                                             \
    WidgetNodeCall{{ctx, base}}.operation();      \
  }
#include "RustUiWidgetNodes.inc"
#undef UI_ENTRY

#endif
