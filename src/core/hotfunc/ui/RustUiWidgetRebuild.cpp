#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiWidgetRebuild.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_14);
DECLARE_REX_FUNC(__restgprlr_14);
DECLARE_REX_FUNC(__savegprlr_17);
DECLARE_REX_FUNC(__restgprlr_17);
DECLARE_REX_FUNC(__savegprlr_18);
DECLARE_REX_FUNC(__restgprlr_18);
DECLARE_REX_FUNC(ProcessAndSerializeAndProcess3_82BAE2E8);
DECLARE_REX_FUNC(ProcessFloatToInt_82BAE368);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(FloatToIntProcess_82284810);
DECLARE_REX_FUNC(LinearSearch_82284448);
DECLARE_REX_FUNC(sub_82BAD5B0);
DECLARE_REX_FUNC(Serialize_82CA3EB8);
DECLARE_REX_FUNC(ProcessAndClearIndexedRegion_82BBF648);
DECLARE_REX_FUNC(GrowRegion_823F9AE0);
DECLARE_REX_FUNC(sub_82BAE190);

namespace {

constexpr int64_t kWidgetLabels = -2112880640;

struct WidgetCollection { uint32_t items, count, bytes; uint64_t end; };
struct NodeCloneSize { uint32_t extras, payload; };
struct WidgetLink { uint32_t last; bool visited; };
struct WidgetRemap { uint32_t node, inspected, expected, address; };
struct WidgetRoot { uint32_t node, last, parent; bool had_children; };
struct WidgetBlockCopy {
  uint64_t cursor, reads;
  uint32_t count, first, second, third, fourth;
};

struct IndexedGrowth { double scale, capacity_float, scaled_capacity; uint64_t reservation; int64_t truncated_capacity; };
struct WidgetRecordRange { int64_t start, end; uint64_t length; };
struct WidgetRecordGroupRemap { uint64_t source_bytes, record_base; uint32_t key, count; bool visited; };
struct WidgetBlobRemap { uint32_t items, key, value; bool visited; };
struct WidgetBlobStep { uint32_t first, second, first_length, second_length, bytes, total; };

extern "C" {
IndexedGrowth fable2_ui_indexed_growth(uint8_t*, uint32_t, int32_t);
WidgetRecordRange fable2_ui_widget_record_range(uint8_t*, uint32_t);
uint32_t fable2_ui_store_widget_scratch(uint8_t*, uint32_t, uint32_t);
void fable2_ui_init_widget_record_group(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
WidgetRecordGroupRemap fable2_ui_reconnect_widget_record_groups(uint8_t*, uint32_t, uint32_t, uint32_t, int32_t);
WidgetBlobRemap fable2_ui_reconnect_widget_blob_groups(uint8_t*, uint32_t, uint32_t, uint32_t, int32_t);
uint32_t fable2_ui_copy_widget_words(uint8_t*, uint32_t, uint32_t, uint32_t);
WidgetBlobStep fable2_ui_widget_blob_step(uint8_t*, uint32_t, uint32_t);
void fable2_ui_init_widget_blob_group(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, bool);
WidgetCollection fable2_ui_widget_collection(uint8_t*, uint32_t);
NodeCloneSize fable2_ui_measure_widget_clone(uint8_t*, uint32_t, bool);
void fable2_ui_init_widget_clone(uint8_t*, uint32_t, uint32_t);
WidgetLink fable2_ui_chain_widget_allocation(uint8_t*, uint32_t, uint32_t, uint32_t);
WidgetRemap fable2_ui_remap_widget_nodes(uint8_t*, uint32_t, uint32_t, uint32_t);
WidgetRoot fable2_ui_attach_widget_clone_root(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
WidgetBlockCopy fable2_ui_clone_widget_bindings(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
double fable2_ui_indexed_group_scale(uint8_t*);
}

struct WidgetRebuild : fable2::ui::GuestFrame {
  void Invoke(uint64_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void VCall(uint32_t slot, uint32_t resume, PPCRegister& table, PPCRegister& method) const {
    table.u64 = REX_LOAD_U32(ctx.r3.u32);
    method.u64 = REX_LOAD_U32(table.u32 + slot);
    Invoke(method.u64, resume);
  }

  void AppendChain(uint32_t owner, uint32_t offset, uint32_t tail) const {
    const auto linked = fable2_ui_chain_widget_allocation(base, owner, offset, tail);
    ctx.r11.u64 = linked.last;
    if (linked.visited) ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
  }

  void ReleaseScratch(uint32_t zero, uint32_t get, uint32_t release) const {
    REX_STORE_U32(ctx.r1.u32 + 136, zero);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r1.u32 + 132);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
    Call(GetSingleton_82BA8718, get);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r31.u32 * 4u;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void MeasureCloneNodes() const {
    auto span = fable2_ui_widget_collection(base, ctx.r24.u32);
    ctx.r10.u64 = span.count;
    ctx.r11.u64 = span.bytes;
    ctx.r31.u64 = span.items;
    ctx.r9.u64 = span.end;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r5.u64 = 1;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r3.u64 = ctx.r23.u64;
      VCall(76, 0x82BAD248, ctx.r11, ctx.r10);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r7.u64 = 0 - ctx.r9.u64;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      ctx.r6.u64 = ctx.r9.u32 == 0 ? 0 : UINT64_MAX;
      ctx.xer.ca = ctx.r9.u32 == 0;
      const auto sizes = fable2_ui_measure_widget_clone(base, ctx.r8.u32, ctx.r9.u32 != 0);
      ctx.r5.u64 = sizes.extras;
      ctx.r10.u64 = sizes.extras * 8u;
      ctx.r11.u64 = (ctx.r9.u32 ? 0x3c00000000ull : 0) | sizes.payload;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
      Call(ProcessFloatToInt_82BAE368, 0x82BAD280);
      span = fable2_ui_widget_collection(base, ctx.r24.u32);
      ctx.r10.u64 = span.bytes;
      ctx.r11.u64 = span.items;
      ctx.r31.u64 += 4;
      ctx.r9.u64 = span.end;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
    }
  }

  void CopyCloneNodes() const {
    ctx.r21.u64 = ctx.r30.u64 = ctx.r25.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r20.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r11.s64 = ctx.r10.s64 = kWidgetLabels;
    ctx.r31.u64 = 0;
    ctx.r28.u64 = ctx.r20.u64;
    ctx.r27.s64 = kWidgetLabels - 12480;
    ctx.r26.s64 = kWidgetLabels - 12608;
    do {
      const uint32_t sizes = REX_LOAD_U32(ctx.r1.u32 + 128);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      const uint32_t bytes = REX_LOAD_U32(sizes + ctx.r31.u32);
      ctx.r11.u64 = bytes;
      const bool first = ctx.cr6.eq;
      auto& pending = first ? ctx.r30 : ctx.r29;
      pending.u64 = ctx.r11.u64 + 8;
      Call(GetSingleton_82BA8718, first ? 0x82BAD308 : 0x82BAD2E0);
      ctx.r4.u64 = pending.u64;
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r6.u64 = ctx.r26.u64;
      ctx.r7.u64 = first ? 284 : 279;
      Call(ProcessIndexedRegion2_82BA8F18, first ? 0x82BAD31C : 0x82BAD2F4);
      if (!first) REX_STORE_U32(ctx.r30.u32, ctx.r3.u32);
      ctx.r30.u64 = ctx.r3.u64;
      if (first) ctx.r25.u64 = ctx.r30.u64;
      const uint32_t source_sizes = REX_LOAD_U32(ctx.r1.u32 + 128);
      ctx.r29.u64 = ctx.r30.u64 + 8;
      ctx.r3.u64 = ctx.r29.u64;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r29.u32);
      ctx.r11.u64 = REX_LOAD_U32(source_sizes + ctx.r31.u32);
      fable2_ui_init_widget_clone(base, ctx.r30.u32, ctx.r11.u32);
      ctx.r10.u64 = ctx.r11.u64 + 8;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32 + 32);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
      ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r31.u32);
      ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r31.u32);
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BAD358);
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r6.u64 = 1;
      ctx.r5.u64 = 4;
      ctx.r3.u64 = ctx.r23.u64;
      VCall(80, 0x82BAD378, ctx.r7, ctx.r11);
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r23.u64;
      Call(sub_82BAD5B0, 0x82BAD384);
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r22.u64;
      Call(FloatToIntProcess_82284810, 0x82BAD390);
      ctx.xer.ca = ctx.r28.u32 != 0;
      --ctx.r28.u64;
      ctx.cr0.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
      ctx.r31.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void ReconnectCloneNodes() const {
    AppendChain(ctx.r23.u32, 72, ctx.r25.u32);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r24.u32 + 40);
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      const auto remap =
          fable2_ui_remap_widget_nodes(base, ctx.r24.u32, ctx.r22.u32, ctx.r6.u32);
      ctx.r11.u64 = remap.node;
      ctx.r7.u64 = ctx.r6.u64 * 4;
      ctx.r10.u64 = ctx.r7.u64;
      ctx.r8.u64 = ctx.r5.u64 = 0;
      ctx.r9.u64 = remap.address;
      ctx.r4.u64 = remap.inspected;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
    const auto root =
        fable2_ui_attach_widget_clone_root(base, ctx.r24.u32, ctx.r22.u32, ctx.r19.u32, ctx.r18.u32);
    ctx.r11.u64 = root.last;
    ctx.r9.u64 = root.node;
    ctx.r10.u64 = root.parent;
    ctx.cr6.compare<uint32_t>(ctx.r18.u32, 0, ctx.xer);
  }

  void RegisterClones() const {
    ctx.cr6.compare<int32_t>(ctx.r20.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r11.s64 = -2113929216;
    ctx.r29.u64 = 0;
    ctx.r28.u64 = ctx.r20.u64;
    ctx.r27.s64 = -2092171264;
    ctx.r26.s64 = -2113929216 + 3224;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 32);
      ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
      ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 30);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 8, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r30.u64;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 - 7424);
        Call(LinearSearch_82284448, 0x82BAD508);
        ctx.r31.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r3.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
          VCall(20, 0x82BAD528, ctx.r11, ctx.r10);
          ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
          ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32);
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
          if (ctx.cr6.eq) ctx.r11.u64 = ctx.r26.u64;
          ctx.r5.u64 = ctx.r11.u64;
          ctx.r4.u64 = ctx.r30.u64;
          VCall(8, 0x82BAD554, ctx.r10, ctx.r9);
          ctx.r3.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
          VCall(20, 0x82BAD568, ctx.r8, ctx.r7);
          ctx.r5.u64 = ctx.r30.u64;
          ctx.r4.u64 = ctx.r23.u64;
          VCall(16, 0x82BAD580, ctx.r6, ctx.r11);
        }
      }
      ctx.xer.ca = ctx.r28.u32 != 0;
      --ctx.r28.u64;
      ctx.r29.u64 += 4;
      ctx.cr0.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    } while (!ctx.cr0.eq);
  }

  void CloneNodes() const {
    Enter(__savegprlr_18, 0x82BAD1E0, 272);
    ctx.r24.u64 = ctx.r4.u64;
    ctx.r11.s64 = -2113273856;
    ctx.r23.u64 = ctx.r3.u64;
    ctx.r18.u64 = ctx.r6.u64;
    ctx.r6.u64 = 0;
    ctx.r20.u64 = REX_LOAD_U32(ctx.r24.u32 + 40);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_indexed_group_scale(base);
    ctx.r22.u64 = ctx.r5.u64;
    ctx.r4.u64 = ctx.r20.u64;
    ctx.r19.u64 = ctx.r7.u64;
    Call(ProcessAndSerializeAndProcess3_82BAE2E8, 0x82BAD214);
    MeasureCloneNodes();
    CopyCloneNodes();
    ReconnectCloneNodes();
    RegisterClones();
    ReleaseScratch(ctx.r21.u32, 0x82BAD59C, 0x82BAD5A8);
    Leave(__restgprlr_18, 272);
  }

  void InspectInlineBindings() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
    ctx.r30.u64 = 0;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 12);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r24.u32 + ctx.r11.u32);
    if (ctx.cr6.gt) {
      ctx.r31.u64 = 0;
      do {
        ctx.r11.u64 = uint64_t(REX_LOAD_U32(ctx.r26.u32 + 8)) + ctx.r31.u64;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r27.u32, ctx.xer);
        if (ctx.cr6.eq) {
          REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
          ctx.r4.u64 = ctx.r1.u64 + 80;
          ctx.r3.u64 = ctx.r1.u64 + 96;
          Call(ProcessFloatToInt_82BAE368, 0x82BAEDD8);
        }
        ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 12);
        ++ctx.r30.u64;
        ctx.r31.u64 += 16;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
  }

  void InspectLinkedBindings() const {
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r17.u64;
    VCall(76, 0x82BAEE08, ctx.r11, ctx.r10);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r26.u32 + 24);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
      ctx.r31.u64 = ctx.r29.u64 + 12;
      ctx.r30.u64 = 0;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        do {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
          if (ctx.cr6.eq) {
            ctx.r4.u64 = ctx.r1.u64 + 80;
            ctx.r3.u64 = ctx.r1.u64 + 96;
            Call(ProcessFloatToInt_82BAE368, 0x82BAEE50);
          }
          ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
          ++ctx.r30.u64;
          ctx.r31.u64 += 16;
          ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
          REX_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
        } while (ctx.cr6.lt);
      }
      ctx.r29.u64 = REX_LOAD_U32(ctx.r29.u32);
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    }
  }

  void CloneCollectedBindings() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r11.u64 = ctx.r11.u32 * 16u;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    ctx.r31.u64 = ctx.r11.u64 + 12;
    const bool first = ctx.cr6.eq;
    Call(GetSingleton_82BA8718, first ? 0x82BAEEB8 : 0x82BAEE94);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r23.u64;
    ctx.r6.u64 = ctx.r22.u64;
    ctx.r7.u64 = first ? 236 : 231;
    Call(ProcessIndexedRegion2_82BA8F18, first ? 0x82BAEECC : 0x82BAEEA8);
    if (!first) REX_STORE_U32(ctx.r28.u32, ctx.r3.u32);
    ctx.r28.u64 = ctx.r3.u64;
    if (first) ctx.r18.u64 = ctx.r28.u64;
    const uint32_t replacements = REX_LOAD_U32(ctx.r19.u32 + 32);
    const uint32_t replacement = REX_LOAD_U32(replacements + ctx.r24.u32);
    const auto copied = fable2_ui_clone_widget_bindings(
        base, ctx.r28.u32, ctx.r31.u32, ctx.r1.u32, replacement);
    ctx.r11.u64 = copied.cursor;
    ctx.r8.u64 = replacement;
    ctx.r10.u64 = copied.count;
    if (copied.count != 0) {
      ctx.r9.u64 = copied.reads;
      ctx.r7.u64 = copied.fourth;
      ctx.r5.u64 = copied.first;
      ctx.r4.u64 = copied.second;
      ctx.r3.u64 = copied.third;
      ctx.r6.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r6.s32, ctx.xer);
    } else {
      ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
      ctx.r7.u64 = ctx.r9.u64;
      ctx.cr6.compare<int32_t>(ctx.r7.s32, 0, ctx.xer);
    }
  }

  static uint64_t Offset(uint32_t index, uint32_t stride) {
    return uint32_t(index * stride);
  }

  uint32_t Local(uint32_t offset) const { return ctx.r1.u32 + offset; }
  uint32_t Load(uint32_t offset) const { return REX_LOAD_U32(Local(offset)); }
  void Store(uint32_t offset, uint32_t value) const { REX_STORE_U32(Local(offset), value); }

  void BeginSerialization(uint32_t resume) const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_14, resume);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 160, ctx.f31.u64);
    Frame(512);
  }

  void EndSerialization() const {
    ctx.r1.u64 += 512;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 160);
    __restgprlr_14(ctx, base);
  }

  void InitSerializationScratch(uint32_t offset, uint32_t resume) const {
    ctx.fpscr.disableFlushMode();
    Store(offset + 44, std::bit_cast<uint32_t>(static_cast<float>(ctx.f31.f64)));
    Store(offset + 32, 0);
    Store(offset + 36, 0);
    Store(offset + 40, 0);
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r1.u64 + offset;
    Call(Serialize_82CA3EB8, resume);
  }

  void ReserveScratch(uint32_t offset, PPCFunc* grow, uint32_t resume) const {
    ctx.r5.u64 = ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + offset;
    Call(grow, resume);
  }

  void InitSerializationVector(uint32_t offset, uint32_t resume) const {
    ctx.r6.u64 = ctx.r4.u64 = 0;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = ctx.f31.f64;
    ctx.r3.u64 = ctx.r1.u64 + offset;
    Call(ProcessAndSerializeAndProcess3_82BAE2E8, resume);
  }

  void AppendSerializationVector(uint32_t offset, uint32_t slot, uint32_t resume) const {
    ctx.r4.u64 = ctx.r1.u64 + slot;
    ctx.r3.u64 = ctx.r1.u64 + offset;
    Call(ProcessFloatToInt_82BAE368, resume);
  }

  void GrowSerializationScratch(uint32_t offset, uint32_t saved_capacity, uint32_t saved_growth,
                                uint32_t resume) const {
    ctx.r11.s64 = ctx.r11.s32;
    const auto growth = fable2_ui_indexed_growth(base, Local(offset), ctx.r11.s32);
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = growth.scale;
    ctx.r5.u64 = 0;
    REX_STORE_U64(Local(saved_capacity), ctx.r11.u64);
    ctx.f13.u64 = ctx.r11.u64;
    ctx.f12.f64 = static_cast<double>(ctx.f13.s64);
    ctx.r3.u64 = ctx.r1.u64 + offset;
    ctx.f11.f64 = growth.capacity_float;
    ctx.f10.f64 = growth.scaled_capacity;
    ctx.f9.s64 = growth.truncated_capacity;
    REX_STORE_U64(Local(saved_growth), ctx.f9.u64);
    ctx.r11.u64 = Load(saved_growth + 4);
    ctx.r4.u64 = growth.reservation;
    Call(ProcessAndClearIndexedRegion_82BBF648, resume);
  }

  void FreeSerializationScratch(uint32_t offset, uint32_t resume, bool clear) const {
    Store(offset + 40, 0);
    ctx.r31.u64 = Load(offset + 36);
    ctx.r30.u64 = Load(offset + 32);
    Call(GetSingleton_82BA8718, resume);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = Offset(ctx.r31.u32, 4);
    Call(ProcessIndexedRegion_82BA9068, resume + 12);
    if (clear) {
      Store(offset + 36, 0);
      Store(offset + 32, 0);
    }
  }

  bool InRange(PPCRegister& value, PPCRegister& end) const {
    ctx.cr6.compare<int32_t>(value.s32, end.s32, ctx.xer);
    return ctx.cr6.lt;
  }

  void StepCount(PPCRegister& count, PPCRegister& offset, unsigned stride) const {
    ctx.xer.ca = count.u32 != 0;
    --count.u64;
    ctx.cr0.compare<int32_t>(count.s32, 0, ctx.xer);
    offset.u64 += stride;
  }

  void SelectRecordGroupItems() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 24);
    ctx.r31.u64 = ctx.r11.u64 + ctx.r30.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r24.u32, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r11.u64 = Load(132);
    ctx.cr6.compare<int32_t>(ctx.r7.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) {
      GrowSerializationScratch(96, 240, 88, 0x82BAE70C);
      ctx.r7.u64 = Load(136);
    }
    ctx.r11.u64 = Load(128);
    ctx.r10.u64 = Offset(ctx.r7.u32, 4);
    ctx.r8.u64 = 1;
    ctx.r9.u64 = Load(136);
    ctx.r7.u64 = fable2_ui_store_widget_scratch(base, Local(96), ctx.r31.u32);
  }

  void SelectRecordSubgroups() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 16);
    ctx.r8.u64 = 0;
    ctx.r28.u64 = ctx.r11.u64 + ctx.r27.u64;
    const auto range = fable2_ui_widget_record_range(base, ctx.r28.u32);
    ctx.r11.s64 = range.start;
    ctx.r10.s64 = range.end;
    if (InRange(ctx.r11, ctx.r10)) {
      ctx.r9.u64 = Offset(ctx.r11.u32, 2);
      ctx.r29.u64 = range.length;
      ctx.r11.u64 += ctx.r9.u64;
      ctx.r30.u64 = Offset(ctx.r11.u32, 8);
      do {
        SelectRecordGroupItems();
        StepCount(ctx.r29, ctx.r30, 24);
      } while (!ctx.cr0.eq);
    }
    ctx.r11.u64 = ctx.r8.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    Store(88, ctx.r7.u32);
    AppendSerializationVector(256, 88, 0x82BAE754);
    ctx.r11.u64 = Load(180);
    ctx.r10.u64 = Load(184);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) GrowSerializationScratch(144, 248, 88, 0x82BAE79C);
    ctx.r11.u64 = Load(184);
    ctx.r26.u64 = 1;
    ctx.r10.u64 = Load(176);
    ctx.r9.u64 = Offset(ctx.r11.u32, 4);
    ctx.r8.u64 = ctx.r11.u64;
    ctx.r6.u64 = fable2_ui_store_widget_scratch(base, Local(144), ctx.r28.u32);
    ctx.r7.u64 = Load(136);
  }

  void CollectRecordGroups() const {
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r7.u64 = Load(136);
    ctx.r20.u64 = 0;
    ctx.r19.u64 = ctx.r30.u64;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r14.u32 + 32);
      ctx.r21.u64 = 0;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r18.u32 + 12);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      ctx.r24.u64 = REX_LOAD_U32(ctx.r20.u32 + ctx.r11.u32);
      if (ctx.cr6.gt) {
        ctx.r22.u64 = 0;
        do {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
          ctx.r26.u64 = 0;
          ctx.r25.u64 = ctx.r11.u64 + ctx.r22.u64;
          const auto range = fable2_ui_widget_record_range(base, ctx.r25.u32);
          ctx.r11.s64 = range.start;
          ctx.r10.s64 = range.end;
          if (InRange(ctx.r11, ctx.r10)) {
            ctx.r27.u64 = Offset(ctx.r11.u32, 8);
            ctx.r23.u64 = range.length;
            do {
              SelectRecordSubgroups();
              StepCount(ctx.r23, ctx.r27, 8);
            } while (!ctx.cr0.eq);
            ctx.r30.u64 = Load(80);
          }
          ctx.r11.u64 = ctx.r26.u8;
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r4.u64 = ctx.r25.u64;
            ctx.r3.u64 = ctx.r1.u64 + 192;
            Call(FloatToIntProcess_82284810, 0x82BAE7E8);
            ctx.r11.u64 = Load(184);
            Store(88, ctx.r11.u32);
            AppendSerializationVector(304, 88, 0x82BAE7FC);
            ctx.r7.u64 = Load(136);
          }
          ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 12);
          ++ctx.r21.u64;
          ctx.r22.u64 += 8;
        } while (InRange(ctx.r21, ctx.r11));
      }
      StepCount(ctx.r19, ctx.r20, 4);
    } while (!ctx.cr0.eq);
  }

  void AllocateRecordGroup(PPCRegister& size, uint32_t continuation, uint32_t first,
                           uint32_t continuation_line, uint32_t first_line) const {
    const bool empty = ctx.cr6.eq;
    Call(GetSingleton_82BA8718, empty ? first : continuation);
    ctx.r4.u64 = size.u64;
    ctx.r5.u64 = ctx.r22.u64;
    ctx.r6.u64 = ctx.r21.u64;
    ctx.r7.u64 = empty ? first_line : continuation_line;
    Call(ProcessIndexedRegion2_82BA8F18, (empty ? first : continuation) + 20);
    if (!empty) REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
    ctx.r31.u64 = ctx.r3.u64;
    if (empty) ctx.r19.u64 = ctx.r31.u64;
  }

  void CopyRecordGroupPayload() const {
    ctx.r9.u64 = ctx.r31.u64 + 20;
    ctx.r10.u64 = Load(176);
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r10.u32);
    ctx.r7.u64 = REX_LOAD_U16(ctx.r8.u32 + 4);
    ctx.r5.u64 = Load(176);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r5.u32);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32);
    ctx.r11.u64 = Load(224);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + ctx.r11.u32);
    fable2_ui_init_widget_record_group(base, ctx.r31.u32, ctx.r30.u32, ctx.r10.u32,
                                      ctx.r4.u32, ctx.r29.u32);
    ctx.r11.u64 = Load(288);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
    if (InRange(ctx.r28, ctx.r8)) {
      ctx.r8.u64 = Offset(ctx.r28.u32, 4);
      do {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + Load(128));
        ctx.r7.u64 = fable2_ui_copy_widget_words(base, ctx.r11.u32, ctx.r9.u32, 6);
        ctx.r10.u64 = ctx.r9.u64 + 24;
        ctx.ctr.u64 = 0;
        ctx.r11.u64 = Load(288);
        ++ctx.r6.u64;
        ctx.r9.u64 += 24;
        ctx.r8.u64 += 4;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
      } while (InRange(ctx.r6, ctx.r10));
    }
  }

  void BuildRecordGroups() const {
    ctx.r8.u64 = Load(232);
    ctx.r9.s64 = ctx.r11.s64 = kWidgetLabels;
    ctx.r10.u64 = ctx.r28.u64 = ctx.r23.u64 = ctx.r31.u64 = ctx.r19.u64 = ctx.r20.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
    ctx.r22.s64 = kWidgetLabels - 12480;
    ctx.r21.s64 = kWidgetLabels - 12160;
    if (!ctx.cr6.gt) return;
    ctx.r11.u64 = Load(288);
    ctx.r25.u64 = 0;
    do {
      ctx.r9.u64 = Load(336);
      ctx.r24.u64 = ctx.r10.u64;
      ctx.r8.u64 = REX_LOAD_U32(ctx.r25.u32 + ctx.r9.u32);
      if (InRange(ctx.r10, ctx.r8)) {
        ctx.r27.u64 = Offset(ctx.r23.u32, 4);
        ctx.r26.u64 = Offset(ctx.r10.u32, 4);
        do {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
          ctx.r29.u64 = ctx.r11.u64 - ctx.r28.u64;
          ctx.r11.u64 = Offset(ctx.r29.u32, 2);
          ctx.r10.u64 = ctx.r29.u64 + ctx.r11.u64;
          ctx.r11.u64 = Offset(ctx.r10.u32, 8);
          ctx.r30.u64 = ctx.r11.u64 + 20;
          AllocateRecordGroup(ctx.r30, 0x82BAE89C, 0x82BAE8C0, 330, 335);
          CopyRecordGroupPayload();
          ctx.r9.u64 = Load(336);
          ++ctx.r24.u64;
          ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
          ++ctx.r23.u64;
          ctx.r27.u64 += 4;
          ctx.r26.u64 += 4;
          ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + ctx.r9.u32);
        } while (InRange(ctx.r24, ctx.r10));
      }
      ctx.r8.u64 = Load(232);
      ++ctx.r20.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + ctx.r9.u32);
      ctx.r25.u64 += 4;
    } while (InRange(ctx.r20, ctx.r8));
    ctx.r30.u64 = Load(80);
  }

  void CopyLinkedRecordGroups() const {
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r29.u64 = 0;
    ctx.r28.u64 = ctx.r30.u64;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r14.u32 + 32);
      ctx.r5.u64 = 4;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
      ctx.r3.u64 = ctx.r16.u64;
      VCall(76, 0x82BAE9E4, ctx.r10, ctx.r9);
      ctx.r8.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r30.u64 = REX_LOAD_U32(ctx.r18.u32 + 32);
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = REX_LOAD_U32(REX_LOAD_U32(ctx.r14.u32 + 32) + ctx.r29.u32);
          do {
            ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
            ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
            if (ctx.cr6.eq) {
              ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
              auto& size = ctx.cr6.eq ? ctx.r31 : ctx.r27;
              size.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
              AllocateRecordGroup(size, 0x82BAEA30, 0x82BAEA58, 375, 380);
              ctx.r4.u64 = ctx.r30.u64;
              ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
              ctx.r3.u64 = ctx.r31.u64;
              Call(MemCpy_SdkRuntime_82CA2C60, 0x82BAEA84);
              REX_STORE_U32(ctx.r31.u32, 0);
              break;
            }
            ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32);
            ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
          } while (!ctx.cr6.eq);
        }
      }
      StepCount(ctx.r28, ctx.r29, 4);
    } while (!ctx.cr0.eq);
    ctx.r30.u64 = Load(80);
  }

  void ReconnectRecordGroups() const {
    const auto remap = fable2_ui_reconnect_widget_record_groups(
        base, ctx.r19.u32, ctx.r14.u32, ctx.r15.u32, ctx.r30.s32);
    ctx.r8.u64 = 0;
    if (remap.visited) {
      ctx.r3.s64 = static_cast<int16_t>(remap.count);
      ctx.r4.u64 = remap.count;
      ctx.r5.u64 = 0;
      ctx.r6.u64 = remap.record_base;
      ctx.r7.u64 = remap.key;
      ctx.r9.u64 = ctx.r3.s64 > 0 ? ctx.r3.u64 : 0;
      ctx.r10.u64 = remap.source_bytes;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
    AppendChain(ctx.r18.u32, 32, ctx.r19.u32);
  }

  void SerializeRecordGroups() const {
    BeginSerialization(0x82BAE508);
    ctx.r18.u64 = ctx.r3.u64;
    ctx.r14.u64 = ctx.r4.u64;
    ctx.r15.u64 = ctx.r5.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r18.u32 + 4);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r14.u32 + 40);
    Store(80, ctx.r30.u32);
    VCall(32, 0x82BAE538, ctx.r11, ctx.r10);
    ctx.r9.s64 = -2113273856;
    ctx.r17.u64 = 0;
    ctx.r8.s64 = ctx.r7.s64 = -2113208320;
    ctx.r31.s64 = ctx.r8.s64 - 6344;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = fable2_ui_indexed_group_scale(base);
    ctx.r29.s64 = ctx.r7.s64 - 6332;
    ctx.r16.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r29.u64;
    InitSerializationScratch(192, 0x82BAE57C);
    ReserveScratch(192, GrowRegion_823F9AE0, 0x82BAE58C);
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r29.u64;
    InitSerializationScratch(144, 0x82BAE5B0);
    ReserveScratch(144, ProcessAndClearIndexedRegion_82BBF648, 0x82BAE5C0);
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r29.u64;
    InitSerializationScratch(96, 0x82BAE5E4);
    ReserveScratch(96, ProcessAndClearIndexedRegion_82BBF648, 0x82BAE5F4);
    InitSerializationVector(256, 0x82BAE608);
    InitSerializationVector(304, 0x82BAE61C);
    CollectRecordGroups();
    BuildRecordGroups();
    CopyLinkedRecordGroups();
    ReconnectRecordGroups();
    FreeSerializationScratch(304, 0x82BAEB94, true);
    FreeSerializationScratch(256, 0x82BAEBB8, true);
    FreeSerializationScratch(96, 0x82BAEBDC, true);
    FreeSerializationScratch(144, 0x82BAEC00, true);
    FreeSerializationScratch(192, 0x82BAEC24, false);
    EndSerialization();
  }

  void RepairNegativeBlobCapacity() const {
    ctx.r10.u64 = Load(180);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (!ctx.cr6.lt) return;
    ctx.r11.s64 = kWidgetLabels;
    ctx.r29.u64 = ctx.r1.u64 + 144;
    ctx.r28.s64 = ctx.r11.s64 - 13456;
    Call(GetSingleton_82BA8718, 0x82BADA68);
    ctx.r4.u64 = 0;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 141;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BADA7C);
    ctx.r10.u64 = Load(184);
    ctx.r4.u64 = Load(176);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r5.u64 = Offset(ctx.r10.u32, 4);
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BADA90);
    ctx.r28.u64 = Load(180);
    ctx.r27.u64 = Load(176);
    Call(GetSingleton_82BA8718, 0x82BADA9C);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r5.u64 = Offset(ctx.r28.u32, 4);
    Call(ProcessIndexedRegion_82BA9068, 0x82BADAA8);
    Store(176, ctx.r29.u32);
    Store(180, 0);
  }

  void CollectBlobSources() const {
    ctx.r31.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r15.s32, 0, ctx.xer);
    Store(80, 0);
    if (!ctx.cr6.gt) return;
    do {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r18.u32 + 32);
      ctx.r11.u64 = Offset(ctx.r31.u32, 4);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r16.u32 + 32);
      ctx.r5.u64 = 1;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
      VCall(76, 0x82BADB48, ctx.r9, ctx.r8);
      ctx.r7.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) AppendSerializationVector(192, 80, 0x82BADB60);
      ++ctx.r31.u64;
      Store(80, ctx.r31.u32);
    } while (InRange(ctx.r31, ctx.r15));
  }

  void GetBlobSelection(const PPCRegister& source, const PPCRegister& offset,
                        uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 32);
    ctx.r9.u64 = Load(224);
    ctx.r3.u64 = ctx.r11.u64 + 76;
    ctx.r10.u64 = REX_LOAD_U32(source.u32 + 32);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + offset.u32);
    ctx.r11.u64 = Offset(ctx.r8.u32, 4);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
    VCall(4, resume, ctx.r7, ctx.r6);
  }

  bool BlobSelectionCoversRow() const {
    ctx.r10.u64 = Load(232);
    ctx.r11.u64 = ctx.r30.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r31.u64 = 0;
      do {
        ctx.r10.u64 = ctx.r11.u8;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) break;
        GetBlobSelection(ctx.r16, ctx.r31, 0x82BADBD8);
        ctx.r11.u64 = REX_LOAD_U16(ctx.r3.u32 + 40);
        if (!InRange(ctx.r25, ctx.r11)) {
          ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 42);
          ctx.r11.u64 += ctx.r10.u64;
          const bool covered = InRange(ctx.r25, ctx.r11);
          ctx.r11.u64 = covered;
        } else {
          ctx.r11.u64 = 0;
        }
        ctx.r10.u64 = Load(232);
        ++ctx.r30.u64;
        ctx.r11.u64 = ctx.r11.u8;
        ctx.r31.u64 += 4;
      } while (InRange(ctx.r30, ctx.r10));
      ctx.r9.u64 = Load(136);
    }
    ctx.r11.u64 = ctx.r11.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void SelectBlobRecords() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
    ctx.r10.u64 = Offset(ctx.r25.u32, 32);
    ctx.r8.u64 = 0;
    ctx.r26.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.r29.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32 + 28);
    ctx.r10.u64 = ctx.r11.u32 & 0x07ffffff;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      do {
        ctx.cr6.compare<int32_t>(ctx.r15.s32, 0, ctx.xer);
        if (ctx.cr6.gt) {
          ctx.r30.u64 = 0;
          ctx.r28.u64 = ctx.r15.u64;
          do {
            ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 32);
            ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32);
            ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
            ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
            if (ctx.cr6.eq) {
              ctx.r11.u64 = Load(132);
              ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
              if (ctx.cr6.eq) {
                GrowSerializationScratch(96, 240, 248, 0x82BADCB4);
                ctx.r9.u64 = Load(136);
              }
              ctx.r11.u64 = Load(128);
              ctx.r10.u64 = Offset(ctx.r9.u32, 4);
              ctx.r8.u64 = 1;
              ctx.r9.u64 = fable2_ui_store_widget_scratch(base, Local(96), ctx.r31.u32);
            }
            StepCount(ctx.r28, ctx.r30, 4);
          } while (!ctx.cr0.eq);
        }
        const auto blob = fable2_ui_widget_blob_step(base, ctx.r31.u32, ctx.r26.u32);
        ++ctx.r29.u64;
        ctx.r7.u64 = blob.first;
        ctx.r6.u64 = blob.total;
        ctx.r5.u64 = blob.second_length + 1;
        ctx.r4.u64 = blob.first / 2 + 1;
        ctx.r10.u64 = blob.first_length;
        ctx.r3.u64 = blob.total & 0x07ffffff;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r3.u32, ctx.xer);
        ctx.r11.u64 = blob.bytes;
        ctx.r31.u64 += ctx.r11.u64;
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = ctx.r8.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      AppendSerializationVector(304, 80, 0x82BADD38);
      ctx.r11.u64 = Load(136);
      Store(80, ctx.r11.u32);
      AppendSerializationVector(256, 80, 0x82BADD4C);
      ctx.r9.u64 = Load(136);
    }
  }

  void CollectBlobRows() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 12);
    ctx.r25.u64 = 0;
    Store(80, 0);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r9.u64 = Load(136);
    do {
      if (!BlobSelectionCoversRow()) SelectBlobRecords();
      ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 12);
      ++ctx.r25.u64;
      Store(80, ctx.r25.u32);
    } while (InRange(ctx.r25, ctx.r11));
  }

  void AllocateBlobGroup(uint32_t bytes, uint32_t resume, uint32_t line,
                         uint32_t first_resume, uint32_t first_line) const {
    const bool empty = ctx.cr6.eq;
    Call(GetSingleton_82BA8718, empty ? first_resume : resume);
    ctx.r4.u64 = bytes;
    ctx.r5.u64 = ctx.r20.u64;
    ctx.r6.u64 = ctx.r19.u64;
    ctx.r7.u64 = empty ? first_line : line;
    Call(ProcessIndexedRegion2_82BA8F18, (empty ? first_resume : resume) + 20);
    if (!empty) REX_STORE_U32(ctx.r27.u32, ctx.r3.u32);
    ctx.r27.u64 = ctx.r3.u64;
    if (empty) Store(84, ctx.r27.u32);
  }

  void BuildSelectedBlobGroups() const {
    ctx.r9.u64 = Load(344);
    ctx.r10.s64 = ctx.r11.s64 = kWidgetLabels;
    ctx.r29.u64 = ctx.r26.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    ctx.r20.s64 = kWidgetLabels - 12480;
    ctx.r19.s64 = kWidgetLabels - 12328;
    if (!ctx.cr6.gt) return;
    ctx.r30.u64 = 0;
    ctx.r25.u64 = 24;
    do {
      ctx.r11.u64 = Load(336);
      ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
      ctx.r11.u64 = Offset(ctx.r9.u32, 32);
      ctx.r31.u64 = ctx.r11.u64 + ctx.r10.u64;
      AllocateBlobGroup(24, 0x82BADDB0, 408, 0x82BADDD4, 413);
      const uint32_t row = ctx.r31.u32;
      ctx.r31.u64 = 0;
      ctx.r11.u64 = Load(336);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
      fable2_ui_init_widget_blob_group(base, ctx.r27.u32, row, ctx.r10.u32, 0, false);
      ctx.r11.u64 = Load(288);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
      if (InRange(ctx.r29, ctx.r9)) {
        ctx.r28.u64 = Offset(ctx.r29.u32, 4);
        do {
          ctx.r11.u64 = Load(128);
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
          const bool first = ctx.cr6.eq;
          ctx.r3.u64 = ctx.r18.u64;
          ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r11.u32);
          Call(sub_82BAE190, first ? 0x82BADE4C : 0x82BADE3C);
          if (!first) REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
          ctx.r31.u64 = ctx.r3.u64;
          if (first) REX_STORE_U32(ctx.r27.u32 + 20, ctx.r31.u32);
          ctx.r11.u64 = Load(288);
          ++ctx.r29.u64;
          ctx.r28.u64 += 4;
          ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
        } while (InRange(ctx.r29, ctx.r10));
      }
      ctx.r10.u64 = Load(344);
      ++ctx.r26.u64;
      ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
      ctx.r30.u64 += 4;
    } while (InRange(ctx.r26, ctx.r10));
  }

  void BuildFullBlobRow() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
    ctx.r11.u64 = Offset(ctx.r26.u32, 32);
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    ctx.r28.u64 = ctx.r11.u64 + ctx.r10.u64;
    AllocateBlobGroup(56, 0x82BADF00, 455, 0x82BADF24, 460);
    fable2_ui_init_widget_blob_group(base, ctx.r27.u32, ctx.r28.u32, ctx.r26.u32, ctx.r25.u32, true);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 28);
    ctx.ctr.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
    ctx.r29.u64 = 0;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r28.u32 + 28);
    ctx.r30.u64 = 0;
    ctx.r10.u64 = ctx.r11.u32 & 0x07ffffff;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    do {
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      const bool first = ctx.cr6.eq;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r18.u64;
      Call(sub_82BAE190, first ? 0x82BADFB8 : 0x82BADFA8);
      if (!first) REX_STORE_U32(ctx.r29.u32, ctx.r3.u32);
      ctx.r29.u64 = ctx.r3.u64;
      if (first) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
        REX_STORE_U32(ctx.r27.u32 + 20, ctx.r29.u32);
        REX_STORE_U32(ctx.r11.u32 + 28, 0);
      }
      const auto blob = fable2_ui_widget_blob_step(base, ctx.r31.u32, ctx.r28.u32);
      ++ctx.r30.u64;
      ctx.r8.u64 = blob.total;
      ctx.r7.u64 = blob.first / 2 + 1;
      ctx.r9.u64 = blob.second_length & 1;
      ctx.r10.u64 = blob.first_length + ctx.r9.u64;
      ctx.r6.u64 = blob.total & 0x07ffffff;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r6.u32, ctx.xer);
      ctx.r5.u64 = ctx.r10.u64 + blob.second_length;
      ctx.r11.u64 = blob.bytes;
      ctx.r31.u64 += ctx.r11.u64;
    } while (ctx.cr6.lt);
  }

  void BuildFullBlobGroups() const {
    ctx.r11.u64 = Load(232);
    ctx.r21.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r22.u64 = 0;
    ctx.r23.u64 = 56;
    do {
      GetBlobSelection(ctx.r14, ctx.r22, 0x82BADEC8);
      ctx.r25.u64 = ctx.r3.u64;
      ctx.r5.u64 = REX_LOAD_U16(ctx.r25.u32 + 40);
      ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + 42);
      ctx.r26.u64 = ctx.r5.u64;
      ctx.r4.u64 = ctx.r11.u64 + ctx.r5.u64;
      ctx.r24.s64 = static_cast<int16_t>(ctx.r4.u16);
      while (InRange(ctx.r26, ctx.r24)) {
        BuildFullBlobRow();
        ctx.r11.u64 = uint16_t(ctx.r26.u32 + 1);
        ctx.r26.u64 = ctx.r11.u64;
      }
      ctx.r11.u64 = Load(232);
      ++ctx.r21.u64;
      ctx.r22.u64 += 4;
    } while (InRange(ctx.r21, ctx.r11));
  }

  void ReconnectBlobGroups() const {
    ctx.r7.u64 = Load(84);
    const auto remap = fable2_ui_reconnect_widget_blob_groups(
        base, ctx.r7.u32, ctx.r16.u32, ctx.r14.u32, ctx.r15.s32);
    ctx.r8.u64 = 0;
    if (ctx.r7.u32 != 0) ctx.r10.u64 = 0;
    if (remap.visited) {
      ctx.r4.u64 = remap.key;
      ctx.r5.u64 = remap.value;
      ctx.r6.u64 = remap.items;
      ctx.r9.u64 = 0;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
    AppendChain(ctx.r18.u32, 28, ctx.r7.u32);
  }

  void SerializeBlobGroups() const {
    BeginSerialization(0x82BAD9E0);
    ctx.r11.s64 = -2113273856;
    ctx.r16.u64 = ctx.r4.u64;
    ctx.r18.u64 = ctx.r3.u64;
    ctx.r15.u64 = REX_LOAD_U32(ctx.r16.u32 + 40);
    ctx.r14.u64 = ctx.r5.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = fable2_ui_indexed_group_scale(base);
    InitSerializationVector(304, 0x82BADA14);
    ctx.r17.u64 = 0;
    ctx.r11.s64 = ctx.r10.s64 = -2113208320;
    ctx.r31.s64 = ctx.r11.s64 - 6344;
    ctx.r30.s64 = ctx.r10.s64 - 6332;
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    InitSerializationScratch(144, 0x82BADA4C);
    RepairNegativeBlobCapacity();
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    InitSerializationScratch(96, 0x82BADAD4);
    ReserveScratch(96, ProcessAndClearIndexedRegion_82BBF648, 0x82BADAE4);
    InitSerializationVector(256, 0x82BADAF8);
    Store(84, 0);
    ctx.r27.u64 = 0;
    InitSerializationVector(192, 0x82BADB14);
    CollectBlobSources();
    CollectBlobRows();
    BuildSelectedBlobGroups();
    BuildFullBlobGroups();
    ReconnectBlobGroups();
    FreeSerializationScratch(192, 0x82BAE0E4, true);
    FreeSerializationScratch(256, 0x82BAE108, true);
    FreeSerializationScratch(96, 0x82BAE12C, true);
    FreeSerializationScratch(144, 0x82BAE150, true);
    FreeSerializationScratch(304, 0x82BAE174, false);
    EndSerialization();
  }

  void CloneBindings() const {
    Enter(__savegprlr_17, 0x82BAECF8, 272);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r20.u64 = ctx.r4.u64;
    ctx.r25.u64 = 0;
    ctx.r19.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r18.u64 = 0;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r20.u32 + 40);
    VCall(32, 0x82BAED2C, ctx.r11, ctx.r10);
    ctx.r9.s64 = -2113273856;
    ctx.r8.s64 = ctx.r7.s64 = -2113208320;
    REX_STORE_U32(ctx.r1.u32 + 128, 0);
    REX_STORE_U32(ctx.r1.u32 + 132, 0);
    REX_STORE_U32(ctx.r1.u32 + 136, 0);
    ctx.r17.u64 = ctx.r3.u64;
    ctx.r6.s64 = -2113208320 - 6344;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r26.u32 + 12);
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_indexed_group_scale(base);
    ctx.r5.s64 = -2113208320 - 6332;
    REX_STORE_U32(ctx.r1.u32 + 140, std::bit_cast<uint32_t>(static_cast<float>(ctx.f0.f64)));
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(Serialize_82CA3EB8, 0x82BAED68);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndClearIndexedRegion_82BBF648, 0x82BAED78);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = ctx.r10.s64 = kWidgetLabels;
      ctx.r24.u64 = 0;
      ctx.r21.u64 = ctx.r31.u64;
      ctx.r23.s64 = kWidgetLabels - 12480;
      ctx.r22.s64 = kWidgetLabels - 12024;
      do {
        InspectInlineBindings();
        InspectLinkedBindings();
        CloneCollectedBindings();
        ReleaseScratch(ctx.r25.u32, 0x82BAEF58, 0x82BAEF64);
        ctx.xer.ca = ctx.r21.u32 != 0;
        --ctx.r21.u64;
        ctx.cr0.compare<int32_t>(ctx.r21.s32, 0, ctx.xer);
        REX_STORE_U32(ctx.r1.u32 + 132, 0);
        ctx.r24.u64 += 4;
        REX_STORE_U32(ctx.r1.u32 + 128, 0);
      } while (!ctx.cr0.eq);
    }
    AppendChain(ctx.r26.u32, 24, ctx.r18.u32);
    ReleaseScratch(ctx.r25.u32, 0x82BAEFBC, 0x82BAEFC8);
    Leave(__restgprlr_17, 272);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)      \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                  \
      return;                                     \
    }                                             \
    WidgetRebuild{{ctx, base}}.operation();       \
  }
#include "RustUiWidgetRebuild.inc"
#undef UI_ENTRY

#endif
