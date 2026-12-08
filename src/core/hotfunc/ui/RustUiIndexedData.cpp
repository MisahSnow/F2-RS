#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol) DECLARE_REX_FUNC(symbol);
#include "RustUiIndexedData.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_21);
DECLARE_REX_FUNC(__restgprlr_21);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(sub_82BAC6E8);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(ProcessAndClearIndexedRegion_82BBF648);
DECLARE_REX_FUNC(ProcessAndIndexRegionAndProcess_82BAF4B0);
DECLARE_REX_FUNC(Serialize_82CA3EB8);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(MemMove_SdkRuntime_82CAA2E0);

namespace {

constexpr int64_t kLabelPage = -2112880640;
constexpr int64_t kFloatPage = -2113273856;
constexpr int64_t kEmptyLabel = -2113929216 + 3224;

struct IndexedCounts { uint32_t capacity, length; };
struct IndexedGrowth {
  double scale, capacity_float, scaled_capacity;
  uint64_t reservation;
  int64_t truncated_capacity;
};
struct IndexedPairAppend { uint32_t initial_storage, last_word, initial_offset, storage, length; };
struct IndexedPointerAppend { uint32_t storage, offset, length; };
struct IndexedRegion { uint64_t object; int64_t label; };
struct IndexedSpan { uint32_t source, bytes, length; uint64_t end; };
struct IndexedMatch {
  uint64_t end, cursor;
  uint32_t node, candidate, key;
  bool inspected, matches;
};
struct IndexedKeyPosition {
  uint64_t initial_end, cursor, end, index;
  uint32_t bytes, source, node, candidate;
  bool matches;
};
struct IndexedPairPosition {
  uint64_t cursor, end, index;
  uint32_t first_source, first_length, source, last_word;
  bool matches;
};
struct IndexedMove {
  uint64_t target, remaining;
  uint32_t offset, buffer, bytes;
};
struct IndexedGroupAppend {
  IndexedPointerAppend previous;
  uint64_t end;
  uint32_t current, node;
};
struct WidgetAllocation {
  uint32_t data, count, tail, extra;
  uint64_t grouped, sum;
  uint32_t bytes;
};
struct ControlRow { uint64_t payload; uint32_t offset, data, length; };
struct IndexedAllocation { uint32_t source, capacity, bytes; };
struct IndexedStringSlot { uint32_t list; uint64_t string; uint32_t data; };

extern "C" {
IndexedCounts fable2_ui_indexed_data_counts(uint8_t*, uint32_t);
IndexedGrowth fable2_ui_indexed_growth(uint8_t*, uint32_t, int32_t);
IndexedPairAppend fable2_ui_append_indexed_pair(uint8_t*, uint32_t, uint32_t);
IndexedPointerAppend fable2_ui_append_indexed_pointer(uint8_t*, uint32_t, uint32_t);
double fable2_ui_initialize_indexed_data(uint8_t*, uint32_t, double);
double fable2_ui_default_indexed_region_scale(uint8_t*);
void fable2_ui_indexed_region_initializers(uint64_t, IndexedRegion*);
void fable2_ui_init_pool_string(uint8_t*, uint32_t, bool);
IndexedSpan fable2_ui_indexed_data_span(uint8_t*, uint32_t, uint32_t);
IndexedAllocation fable2_ui_release_indexed_data(uint8_t*, uint32_t, uint32_t, bool);
void fable2_ui_clear_indexed_data(uint8_t*, uint32_t);
IndexedStringSlot fable2_ui_indexed_string_slot(uint8_t*, uint32_t, uint64_t, bool);
void fable2_ui_clear_indexed_string(uint8_t*, uint32_t);
uint32_t fable2_ui_clear_embedded_strings(uint8_t*, uint32_t);
IndexedMatch fable2_ui_find_indexed_node(uint8_t*, uint32_t, uint32_t);
IndexedKeyPosition fable2_ui_seek_indexed_key(uint8_t*, uint32_t, uint32_t);
IndexedPairPosition fable2_ui_seek_indexed_pair(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedMove fable2_ui_erase_indexed_slot(uint8_t*, uint32_t, uint64_t, uint32_t);
uint32_t fable2_ui_decrement_indexed_length(uint8_t*, uint32_t, uint32_t, bool);
void fable2_ui_clear_indexed_remove_flag(uint8_t*, uint32_t);
double fable2_ui_indexed_group_scale(uint8_t*);
void fable2_ui_setup_indexed_group(uint8_t*, uint32_t, double);
void fable2_ui_name_indexed_group(uint8_t*, uint32_t, uint32_t);
IndexedGroupAppend fable2_ui_link_indexed_group(uint8_t*, uint32_t, uint32_t, bool);
WidgetAllocation fable2_ui_release_widget_allocation(uint8_t*, uint32_t);
ControlRow fable2_ui_append_control_row(uint8_t*, uint32_t, uint32_t);
void fable2_ui_pool_widget_vtable(uint8_t*, uint32_t, uint32_t);
void fable2_ui_set_indexed_remove_flag(uint8_t*, uint32_t);
}

struct IndexedDataCall : fable2::ui::GuestFrame {
  void Release(uint64_t pointer, uint64_t bytes, uint32_t pool, uint32_t release) const {
    Call(GetSingleton_82BA8718, pool);
    ctx.r4.u64 = pointer;
    ctx.r5.u64 = bytes;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void ReleaseStringList(bool indirect) const {
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    const uint32_t length = indirect ? 56 : 4;
    ctx.r27.u64 = 0;
    do {
      const auto slot = fable2_ui_indexed_string_slot(base, ctx.r30.u32, ctx.r27.u64, indirect);
      ctx.r11.u64 = slot.list;
      ctx.r31.u64 = slot.string;
      ctx.r29.u64 = slot.data;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 6);
        ctx.r25.u64 = ctx.r11.u64 + 1;
        Release(ctx.r29.u64, ctx.r25.u64, indirect ? 0x82BABC1C : 0x82BABB98,
                indirect ? 0x82BABC28 : 0x82BABBA4);
        fable2_ui_clear_indexed_string(base, ctx.r31.u32);
      }
      if (indirect) Release(ctx.r31.u64, 8, 0x82BABC38, 0x82BABC44);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + length);
      ++ctx.r26.u64;
      ctx.r27.u64 += indirect ? 4 : 8;
      ctx.cr6.compare<int32_t>(ctx.r26.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ReleaseStringLists() const {
    Enter(__savegprlr_25, 0x82BABB58, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r26.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ReleaseStringList(false);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
    Release(ctx.r29.u64, ctx.r31.u32 * 8u, 0x82BABBD0, 0x82BABBDC);
    ctx.r11.u64 = fable2_ui_clear_embedded_strings(base, ctx.r30.u32);
    ctx.r26.u64 = 0;
    ReleaseStringList(true);
    Leave(__restgprlr_25, 144);
  }

  void ReleaseGroup() const {
    Enter(__savegprlr_25, 0x82BAC428, 144);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r28.u64 = 0;
    ctx.r29.u64 = ctx.r27.u64 + 4;
    auto span = fable2_ui_indexed_data_span(base, ctx.r29.u32, 4);
    ctx.r11.u64 = span.bytes;
    ctx.r10.u64 = span.end;
    ctx.r30.s64 = static_cast<int32_t>(span.source);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = ctx.r31.u64 + 4;
        const auto child = fable2_ui_release_indexed_data(base, ctx.r11.u32, 8, true);
        ctx.r25.u64 = child.source;
        ctx.r26.u64 = child.capacity;
        Release(ctx.r25.u64, child.bytes, 0x82BAC474, 0x82BAC480);
        fable2_ui_clear_indexed_data(base, ctx.r31.u32 + 4);
        ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32);
        Release(ctx.r31.u64, 52, 0x82BAC490, 0x82BAC49C);
      }
      ctx.r30.u64 += 4;
      span = fable2_ui_indexed_data_span(base, ctx.r29.u32, 4);
      ctx.r11.u64 = span.bytes;
      ctx.r10.u64 = span.end;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    }

    const auto group = fable2_ui_release_indexed_data(base, ctx.r29.u32, 4, true);
    ctx.r31.u64 = group.capacity;
    ctx.r30.u64 = group.source;
    Release(ctx.r30.u64, group.bytes, 0x82BAC4C8, 0x82BAC4D4);
    fable2_ui_clear_indexed_data(base, ctx.r29.u32);
    ctx.r3.u64 = ctx.r27.u64;
    Leave(__restgprlr_25, 144);
  }

  void ReleaseLayoutStorage(bool tail) const {
    ctx.r30.u64 = 0;
    const auto allocation = fable2_ui_release_indexed_data(base, ctx.r31.u32, 4, tail);
    ctx.r29.u64 = allocation.capacity;
    ctx.r28.u64 = allocation.source;
    Release(ctx.r28.u64, allocation.bytes, tail ? 0x82BABEC8 : 0x82BABE98,
            tail ? 0x82BABED4 : 0x82BABEA4);
    fable2_ui_clear_indexed_data(base, ctx.r31.u32);
  }

  void ReleaseLayout() const {
    Enter(__savegprlr_28, 0x82BABE20, 128);
    ctx.r31.u64 = ctx.r3.u64;
    auto span = fable2_ui_indexed_data_span(base, ctx.r31.u32, 4);
    ctx.r11.u64 = span.bytes;
    ctx.r30.u64 = span.source;
    ctx.r10.u64 = span.end;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = 0;
        Call(sub_82BAC420, 0x82BABE54);
        ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32);
        Release(ctx.r29.u64, 52, 0x82BABE5C, 0x82BABE68);
      }
      ctx.r30.u64 += 4;
      span = fable2_ui_indexed_data_span(base, ctx.r31.u32, 4);
      ctx.r11.u64 = span.bytes;
      ctx.r10.u64 = span.end;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    }
    ReleaseLayoutStorage(false);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64 + 48;
    Call(sub_82BAC6E8, 0x82BABEB8);
    ReleaseLayoutStorage(true);
    Leave(__restgprlr_28, 128);
  }

  IndexedMatch FindNode(uint32_t collection, uint32_t key) const {
    const auto found = fable2_ui_find_indexed_node(base, collection, key);
    ctx.r11.u64 = found.cursor;
    ctx.r10.u64 = found.end;
    if (found.inspected) {
      ctx.r9.u64 = found.key;
      ctx.r8.u64 = found.node;
      ctx.r7.u64 = found.candidate;
    }
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    return found;
  }

  void CopyDispatchPairs() const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndIndexRegionAndProcess_82BAF4B0, 0x82BAC5C0);
    auto span = fable2_ui_indexed_data_span(base, ctx.r30.u32, 8);
    ctx.r8.u64 = span.length;
    ctx.r11.u64 = span.bytes;
    ctx.r29.u64 = span.source;
    ctx.r7.u64 = span.end;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r7.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndComputeAndProcess28_82BAC750, 0x82BAC5E4);
      span = fable2_ui_indexed_data_span(base, ctx.r30.u32, 8);
      ctx.r29.u64 += 8;
      ctx.r11.u64 = span.bytes;
      ctx.r10.u64 = span.end;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r10.u32, ctx.xer);
    }
  }

  void InvokeDispatchPairs() const {
    auto span = fable2_ui_indexed_data_span(base, ctx.r31.u32, 8);
    ctx.r11.u64 = span.bytes;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r28.u32 + 80);
    ctx.r10.u64 = span.end;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
      ctx.ctr.u64 = ctx.r11.u64;
      ctx.lr = 0x82BAC630;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      span = fable2_ui_indexed_data_span(base, ctx.r31.u32, 8);
      ctx.r9.u64 = span.length;
      ctx.r10.u64 = span.source;
      ctx.r30.u64 += 8;
      ctx.r11.u64 = span.bytes;
      ctx.r8.u64 = span.end;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r8.u32, ctx.xer);
    }
  }

  void DispatchMatchedPairs(uint64_t source) const {
    const auto allocation = fable2_ui_release_indexed_data(base, ctx.r28.u32 + 48, 8, false);
    ctx.r10.u64 = allocation.capacity;
    ctx.r9.u64 = 0;
    ctx.r11.u64 = source;
    ctx.r4.u64 = 0;
    ctx.r5.u64 = allocation.bytes;
    ctx.r3.u64 = allocation.source;
    ctx.r31.u64 = ctx.r28.u64 + 48;
    ctx.r30.u64 = source + 4;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BAC5B0);
    CopyDispatchPairs();
    InvokeDispatchPairs();
  }

  void DispatchIndexedPairs() const {
    Enter(__savegprlr_27, 0x82BAC4F0, 128);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    const auto first = FindNode(ctx.r28.u32, ctx.r27.u32);
    if (first.matches) {
      const uint64_t node = REX_LOAD_U32(static_cast<uint32_t>(first.cursor));
      ctx.xer.ca = node > UINT32_MAX - 4;
      ctx.r11.u64 = node + 4;
      ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        const auto second = FindNode(ctx.r11.u32, ctx.r27.u32 + 4);
        if (second.matches) {
          DispatchMatchedPairs(REX_LOAD_U32(static_cast<uint32_t>(second.cursor)));
        }
      }
    }
    Leave(__restgprlr_27, 128);
  }

  void GrowIfFull(PPCFunc* grow, uint32_t resume, bool install_receiver,
                  uint64_t collection, uint32_t stack_slot = 80) const {
    const uint32_t address = static_cast<uint32_t>(collection);
    const auto counts = fable2_ui_indexed_data_counts(base, address);
    ctx.r11.u64 = counts.capacity;
    ctx.r10.u64 = counts.length;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (!ctx.cr6.eq) return;

    ctx.fpscr.disableFlushMode();
    const auto growth = fable2_ui_indexed_growth(base, address, ctx.r11.s32);
    ctx.r11.s64 = static_cast<int32_t>(counts.capacity);
    ctx.f0.f64 = growth.scale;
    ctx.r5.u64 = 0;
    ctx.f13.s64 = ctx.r11.s64;
    ctx.f12.f64 = static_cast<double>(ctx.r11.s64);
    ctx.f11.f64 = growth.capacity_float;
    ctx.f10.f64 = growth.scaled_capacity;
    ctx.f9.s64 = growth.truncated_capacity;
    REX_STORE_U64(ctx.r1.u32 + stack_slot, ctx.f9.u64);
    ctx.r11.u64 = static_cast<uint32_t>(growth.truncated_capacity);
    ctx.r4.u64 = growth.reservation;
    if (install_receiver) ctx.r3.u64 = collection;
    Call(grow, resume);
  }

  void CopyIndexedString() const {
    Enter(__savegprlr_28, 0x82BABC88, 128);
    ctx.r11.s64 = ctx.r10.s64 = kLabelPage;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.s64 = kLabelPage - 13592;
    ctx.r28.s64 = kLabelPage - 13468;
    Call(GetSingleton_82BA8718, 0x82BABCA8);
    ctx.r4.u64 = 8;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r7.u64 = 149;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BABCBC);
    ctx.r30.u64 = ctx.r3.u64;
    fable2_ui_init_pool_string(base, ctx.r30.u32, true);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.s64 = kEmptyLabel;
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r11.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(StringInsert_82BA8850, 0x82BABCF4);

    ctx.r31.u64 += 16;
    GrowIfFull(ProcessAndClearIndexedRegion_82BBF648, 0x82BABD40, true, ctx.r31.u64);
    const auto entry = fable2_ui_append_indexed_pointer(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = entry.storage;
    ctx.r9.u64 = entry.offset;
    ctx.r11.u64 = entry.length;
    ctx.r8.u64 = ctx.r11.u64 + 1;
    Leave(__restgprlr_28, 128);
  }

  void Initialize() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kFloatPage - 16596;
    ctx.r11.u64 = 0;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_initialize_indexed_data(base, ctx.r31.u32, ctx.f1.f64);

    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    ctx.r11.s64 = -2113208320;
    if (ctx.cr6.eq) ctx.r6.s64 = ctx.r11.s64 - 6344;
    ctx.r4.u64 = 32;
    ctx.r5.s64 = ctx.r11.s64 - 6332;
    ctx.r3.u64 = ctx.r31.u64;
    Call(Serialize_82CA3EB8, 0x82BAC6C0);
    ctx.r5.u64 = ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndIndexRegionAndProcess_82BAF4B0, 0x82BAC6D0);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void AppendPair() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    GrowIfFull(ProcessAndIndexRegionAndProcess_82BAF4B0, 0x82BAC7B0, false, ctx.r31.u64);

    const auto append = fable2_ui_append_indexed_pair(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r8.u64 = uint64_t(append.initial_storage) + append.initial_offset;
    ctx.r7.u64 = append.last_word;
    ctx.r9.u64 = append.storage;
    ctx.r11.u64 = append.length;
    ctx.r10.u64 = append.length * 8u;
    ctx.r6.u64 = ctx.r11.u64 + 1;
    ctx.r3.u64 = ctx.r10.u64 + ctx.r9.u64;
    LeaveInline(112, true);
  }

  IndexedKeyPosition SeekForRemove(uint32_t collection, uint32_t key, PPCRegister& index) const {
    const auto found = fable2_ui_seek_indexed_key(base, collection, key);
    ctx.r11.u64 = found.cursor;
    ctx.r10.u64 = found.matches ? found.node : found.bytes;
    ctx.r9.u64 = found.matches ? found.candidate : found.end;
    index.u64 = found.index;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    return found;
  }

  void SeekPairForRemove() const {
    const auto pair = fable2_ui_seek_indexed_pair(base, ctx.r31.u32, ctx.r6.u32, ctx.r7.u32);
    ctx.r4.u64 = pair.first_length;
    ctx.r5.u64 = pair.first_source;
    ctx.r10.u64 = pair.index;
    ctx.r11.u64 = pair.cursor;
    if (pair.index != 0) ctx.r8.u64 = pair.end;
    ctx.r9.u64 = pair.end;
    if (pair.matches) ctx.r9.u64 = pair.last_word;
    else if (pair.index != 0) ctx.r9.u64 -= pair.source;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    if (!pair.matches) {
      ctx.r3.u64 = 0;
      return;
    }

    const auto move = fable2_ui_erase_indexed_slot(base, ctx.r31.u32, ctx.r10.u64, 8);
    ctx.r11.u64 = move.remaining;
    ctx.r9.u64 = move.offset;
    ctx.r3.u64 = move.target;
    ctx.r4.u64 = move.target + 8;
    ctx.r5.u64 = move.bytes;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BAC330);
    ctx.r10.u64 = fable2_ui_decrement_indexed_length(base, ctx.r31.u32, 0, false);
    ctx.r11.u64 = ctx.r10.u64 - 1;
    ctx.xer.ca = ctx.r10.u32 != 0;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto allocation = fable2_ui_release_indexed_data(base, ctx.r31.u32, 8, true);
        ctx.r22.u64 = allocation.capacity;
        ctx.r21.u64 = allocation.source;
        Release(ctx.r21.u64, allocation.bytes, 0x82BAC358, 0x82BAC364);
        fable2_ui_clear_indexed_data(base, ctx.r31.u32);
        Release(ctx.r27.u64, 52, 0x82BAC370, 0x82BAC37C);
      }
      RemovePointer(ctx.r30.u32, ctx.r28.u64, 0x82BAC3A0);
      ctx.r11.u64 = fable2_ui_decrement_indexed_length(base, ctx.r30.u32, 0, false);
      ctx.r9.u64 = ctx.r11.u64 - 1;
    }
    ctx.r11.u64 = fable2_ui_indexed_data_counts(base, ctx.r30.u32).length;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r23.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r23.u64;
        Call(sub_82BAC420, 0x82BAC3CC);
        Release(ctx.r23.u64, 52, 0x82BAC3D0, 0x82BAC3DC);
      }
      RemovePointer(ctx.r29.u32, ctx.r26.u64, 0x82BAC400);
      ctx.r11.u64 = fable2_ui_decrement_indexed_length(base, ctx.r29.u32, ctx.r24.u32, true);
      ctx.r9.u64 = 1;
      ctx.r8.u64 = ctx.r11.u64 - 1;
    }
    ctx.r3.u64 = 1;
  }

  void RemovePointer(uint32_t collection, uint64_t index, uint32_t resume) const {
    const auto move = fable2_ui_erase_indexed_slot(base, collection, index, 4);
    ctx.r11.u64 = move.remaining + 1;
    ctx.r10.u64 = move.remaining;
    ctx.r9.u64 = move.buffer;
    ctx.r3.u64 = move.target;
    ctx.r4.u64 = move.target + 4;
    ctx.r5.u64 = move.bytes;
    Call(MemMove_SdkRuntime_82CAA2E0, resume);
  }

  void RemoveIndexedPair() const {
    Enter(__savegprlr_21, 0x82BAC1D0, 176);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r24.u64 = ctx.r8.u64;
    ctx.r25.u64 = 0;
    fable2_ui_clear_indexed_remove_flag(base, ctx.r24.u32);
    ctx.r3.u64 = 0;
    const auto group = SeekForRemove(ctx.r29.u32, ctx.r4.u32, ctx.r26);
    if (group.matches) {
      ctx.r23.u64 = REX_LOAD_U32(static_cast<uint32_t>(group.cursor));
      ctx.xer.ca = ctx.r23.u32 > UINT32_MAX - 4;
      ctx.r30.u64 = ctx.r23.u64 + 4;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        const auto node = SeekForRemove(ctx.r30.u32, ctx.r5.u32, ctx.r28);
        if (node.matches) {
          ctx.r27.u64 = REX_LOAD_U32(static_cast<uint32_t>(node.cursor));
          ctx.r31.u64 = ctx.r27.u64 + 4;
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) SeekPairForRemove();
        }
      }
    }
    Leave(__restgprlr_21, 176);
  }

  bool SeekForAdd(IndexedKeyPosition position, PPCRegister& child, bool top_level) const {
    ctx.r11.u64 = position.cursor;
    ctx.r10.u64 = position.matches ? position.node : position.bytes;
    if (top_level) {
      if (position.matches) ctx.r9.u64 = position.candidate;
      else if (position.index != 0) ctx.r9.u64 = position.bytes;
      if (position.index != 0) ctx.r8.u64 = position.end;
      ctx.r6.u64 = position.initial_end;
      if (!position.matches && position.index != 0) ctx.r10.u64 = position.source;
    } else {
      ctx.r9.u64 = position.matches ? position.candidate : position.end;
    }
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    if (!position.matches) return false;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 4;
    child.u64 = ctx.r11.u64 + 4;
    ctx.cr0.compare<int32_t>(child.s32, 0, ctx.xer);
    return !ctx.cr0.eq;
  }

  void ConstructGroup(bool top_level) const {
    auto& receiver = top_level ? ctx.r30 : ctx.r31;
    ctx.r11.s64 = kLabelPage;
    receiver.s64 = kLabelPage - (top_level ? 13016 : 12988);
    Call(GetSingleton_82BA8718, top_level ? 0x82BABF90 : 0x82BAC0CC);
    ctx.r4.u64 = 52;
    ctx.r5.u64 = receiver.u64;
    ctx.r6.u64 = ctx.r24.u64;
    ctx.r7.u64 = top_level ? 82 : 103;
    Call(ProcessIndexedRegion2_82BA8F18, top_level ? 0x82BABFA4 : 0x82BAC0E0);
    receiver.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(receiver.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      receiver.u64 = ctx.r27.u64;
    } else {
      ctx.fpscr.disableFlushMode();
      fable2_ui_setup_indexed_group(base, receiver.u32, ctx.f31.f64);
      ctx.r29.u64 = receiver.u64 + 4;
      ctx.r6.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r26.u64;
      ctx.r4.u64 = 32;
      Call(Serialize_82CA3EB8, top_level ? 0x82BABFD8 : 0x82BAC114);
      ctx.r5.u64 = ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r29.u64;
      Call(top_level ? ProcessAndClearIndexedRegion_82BBF648 : ProcessAndIndexRegionAndProcess_82BAF4B0,
           top_level ? 0x82BABFE8 : 0x82BAC124);
    }
    const auto& collection = top_level ? ctx.r31 : ctx.r30;
    fable2_ui_name_indexed_group(base, receiver.u32, top_level ? ctx.r28.u32 : ctx.r23.u32);
    GrowIfFull(ProcessAndClearIndexedRegion_82BBF648, top_level ? 0x82BAC03C : 0x82BAC178,
               true, collection.u64);
    const auto appended = fable2_ui_link_indexed_group(base, collection.u32, receiver.u32, top_level);
    ctx.r10.u64 = (appended.previous.length + 1u) * 4u;
    ctx.r9.u64 = appended.current;
    ctx.r8.u64 = appended.end;
    ctx.r11.u64 = appended.node;
    if (top_level) ctx.r30.u64 = ctx.r11.u64 + 4;
    else ctx.r3.u64 = ctx.r11.u64 + 4;
  }

  void AddIndexedPair() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_21, 0x82BABEF0);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 104, ctx.f31.u64);
    Frame(192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r21.u64 = ctx.r7.u64;
    ctx.r26.s64 = -2113208320 - 6332;
    ctx.r7.s64 = kFloatPage;
    ctx.r22.u64 = ctx.r6.u64;
    ctx.r8.s64 = kLabelPage;
    ctx.r9.s64 = -2113208320;
    ctx.f31.f64 = fable2_ui_indexed_group_scale(base);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r23.u64 = ctx.r5.u64;
    ctx.r27.u64 = 0;
    ctx.r25.s64 = -2113208320 - 6344;
    ctx.r24.s64 = kLabelPage - 13128;
    if (!SeekForAdd(fable2_ui_seek_indexed_key(base, ctx.r31.u32, ctx.r28.u32), ctx.r30, true)) {
      ConstructGroup(true);
    }
    if (!SeekForAdd(fable2_ui_seek_indexed_key(base, ctx.r30.u32, ctx.r23.u32), ctx.r3, false)) {
      ConstructGroup(false);
    }
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r22.u32);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r21.u32);
    Call(ProcessAndComputeAndProcess28_82BAC750, 0x82BAC1B8);
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 + 192 - 104);
    Leave(__restgprlr_21, 192);
  }

  void ReleaseControlWidget() const {
    Enter(__savegprlr_27, 0x82BAD7D0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r7.s64 = kLabelPage - 12184;
    const auto memory = fable2_ui_release_widget_allocation(base, ctx.r31.u32);
    ctx.r8.u64 = memory.tail;
    ctx.r9.u64 = memory.count;
    ctx.r10.u64 = memory.extra;
    ctx.r6.u64 = memory.grouped;
    ctx.r11.u64 = memory.sum;
    ctx.r5.u64 = memory.sum + memory.extra;
    ctx.r30.u64 = memory.data;
    ctx.r29.u64 = memory.bytes;
    Release(ctx.r30.u64, ctx.r29.u64, 0x82BAD81C, 0x82BAD828);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
      ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      while (!ctx.cr6.eq) {
        ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32);
        ctx.r27.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
        Release(ctx.r30.u64, ctx.r27.u64, 0x82BAD854, 0x82BAD860);
        ctx.r30.u64 = ctx.r29.u64;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      }
      ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
      Release(ctx.r30.u64, ctx.r29.u64, 0x82BAD878, 0x82BAD884);
      ctx.r11.u64 = ctx.r28.u32;
      REX_STORE_U32(ctx.r31.u32 + 28, ctx.r28.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    ctx.r11.s64 = kLabelPage;
    ctx.r10.s64 = kLabelPage - 12208;
    fable2_ui_pool_widget_vtable(base, ctx.r31.u32, ctx.r10.u32);
    Leave(__restgprlr_27, 128);
  }

  void ReleaseControlTable() const {
    Enter(__savegprlr_26, 0x82BAF040, 144);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = 0;
    auto span = fable2_ui_indexed_data_span(base, ctx.r29.u32, 4);
    ctx.r11.u64 = span.bytes;
    ctx.r30.u64 = span.source;
    ctx.r10.u64 = span.end;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = ctx.r31.u64 + 4;
        const auto slot = fable2_ui_release_indexed_data(base, ctx.r11.u32, 8, true);
        ctx.r27.u64 = slot.capacity;
        ctx.r26.u64 = slot.source;
        Release(ctx.r26.u64, slot.bytes, 0x82BAF084, 0x82BAF090);
        fable2_ui_clear_indexed_data(base, ctx.r31.u32 + 4);
        ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32);
        Release(ctx.r31.u64, 52, 0x82BAF0A0, 0x82BAF0AC);
      }
      ctx.r30.u64 += 4;
      span = fable2_ui_indexed_data_span(base, ctx.r29.u32, 4);
      ctx.r11.u64 = span.bytes;
      ctx.r10.u64 = span.end;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    }
    const auto table = fable2_ui_release_indexed_data(base, ctx.r29.u32, 4, true);
    ctx.r31.u64 = table.capacity;
    ctx.r30.u64 = table.source;
    Release(ctx.r30.u64, table.bytes, 0x82BAF0D8, 0x82BAF0E4);
    fable2_ui_clear_indexed_data(base, ctx.r29.u32);
    REX_STORE_U32(ctx.r29.u32 + 40, 0);
    Release(0, 0, 0x82BAF0F4, 0x82BAF100);
    fable2_ui_clear_indexed_data(base, ctx.r29.u32);
    Leave(__restgprlr_26, 144);
  }

  void AllocateControlLeaf() const {
    ctx.r11.s64 = ctx.r10.s64 = kLabelPage;
    ctx.r30.s64 = kLabelPage - 11872;
    ctx.r29.s64 = kLabelPage - 11752;
    Call(GetSingleton_82BA8718, 0x82BAF194);
    ctx.r4.u64 = 52;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r7.u64 = 78;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BAF1A8);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2113208320;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.r28.s64 = ctx.r11.s64 - 6332;
    if (ctx.cr6.eq) {
      ctx.r30.u64 = 0;
    } else {
      ctx.r10.s64 = kFloatPage;
      ctx.r11.u64 = 0;
      ctx.r9.s64 = -2113208320;
      ctx.r29.u64 = ctx.r30.u64 + 4;
      ctx.r6.s64 = ctx.r9.s64 - 6344;
      ctx.fpscr.disableFlushMode();
      ctx.f0.f64 = fable2_ui_indexed_group_scale(base);
      fable2_ui_setup_indexed_group(base, ctx.r30.u32, ctx.f0.f64);
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r4.u64 = 32;
      Call(Serialize_82CA3EB8, 0x82BAF1F4);
      ctx.r5.u64 = ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndIndexRegionAndProcess_82BAF4B0, 0x82BAF204);
    }
    ctx.r11.s64 = kLabelPage;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.s64 = kLabelPage - 11724;
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r30.u64 + 4;
    Call(Serialize_82CA3EB8, 0x82BAF224);
    GrowIfFull(ProcessAndClearIndexedRegion_82BBF648, 0x82BAF26C, true, ctx.r31.u64);
    const auto appended = fable2_ui_link_indexed_group(base, ctx.r31.u32, ctx.r30.u32, true);
    ctx.r10.u64 = (appended.previous.length + 1u) * 4u;
    ctx.r9.u64 = appended.current;
    ctx.r8.u64 = appended.end;
    ctx.r11.u64 = appended.node;
    ctx.r30.u64 = ctx.r11.u64 + 4;
    fable2_ui_name_indexed_group(base, ctx.r11.u32, ctx.r27.u32);
  }

  void AddControlRow() const {
    Enter(__savegprlr_25, 0x82BAF118, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r25.u64 = ctx.r6.u64;
    const auto position = fable2_ui_seek_indexed_key(base, ctx.r31.u32, ctx.r27.u32);
    ctx.r9.u64 = position.initial_end;
    const auto argument = ctx.r6.u64;
    const bool found = SeekForAdd(position, ctx.r30, true);
    ctx.r6.u64 = argument;
    if (!found) AllocateControlLeaf();
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r26.u32);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r25.u32);
    GrowIfFull(ProcessAndIndexRegionAndProcess_82BAF4B0, 0x82BAF2F0, true, ctx.r30.u64, 88);
    const auto row = fable2_ui_append_control_row(base, ctx.r30.u32, ctx.r1.u32);
    ctx.r9.u64 = row.payload;
    ctx.r8.u64 = row.offset;
    ctx.r10.u64 = row.data;
    ctx.r11.u64 = row.length;
    ctx.r7.u64 = ctx.r11.u64 + 1;
    Leave(__restgprlr_25, 160);
  }

  void EraseControlRow() const {
    const auto pair = fable2_ui_seek_indexed_pair(base, ctx.r31.u32, ctx.r5.u32, ctx.r6.u32);
    ctx.r4.u64 = pair.first_length;
    ctx.r7.u64 = pair.first_source;
    ctx.r10.u64 = pair.index;
    ctx.r11.u64 = pair.cursor;
    ctx.r9.u64 = pair.end;
    if (pair.index != 0) ctx.r8.u64 = pair.end;
    if (!pair.matches && pair.index != 0) ctx.r9.u64 -= pair.source;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    if (!pair.matches) {
      ctx.r3.u64 = 0;
      return;
    }
    const auto move = fable2_ui_erase_indexed_slot(base, ctx.r31.u32, ctx.r10.u64, 8);
    ctx.r11.u64 = move.remaining;
    ctx.r9.u64 = move.offset;
    ctx.r3.u64 = uint64_t(pair.first_source) + move.offset;
    ctx.r4.u64 = ctx.r3.u64 + 8;
    ctx.r5.u64 = move.bytes;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BAF41C);
    ctx.r10.u64 = fable2_ui_decrement_indexed_length(base, ctx.r31.u32, 0, false);
    ctx.r11.u64 = ctx.r10.u64 - 1;
    ctx.xer.ca = ctx.r10.u32 != 0;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      RemovePointer(ctx.r30.u32, ctx.r29.u64, 0x82BAF450);
      ctx.r11.u64 = fable2_ui_decrement_indexed_length(base, ctx.r30.u32, 0, false);
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
      ctx.r9.u64 = ctx.r11.u64 - 1;
      if (!ctx.cr6.eq) {
        const auto allocation = fable2_ui_release_indexed_data(base, ctx.r31.u32, 8, true);
        ctx.r30.u64 = allocation.capacity;
        ctx.r29.u64 = allocation.source;
        Release(ctx.r29.u64, allocation.bytes, 0x82BAF474, 0x82BAF480);
        fable2_ui_clear_indexed_data(base, ctx.r31.u32);
        Release(ctx.r28.u64, 52, 0x82BAF48C, 0x82BAF498);
      }
      ctx.r11.u64 = 1;
      fable2_ui_set_indexed_remove_flag(base, ctx.r26.u32);
    }
    ctx.r3.u64 = 1;
  }

  void RemoveControlRow() const {
    Enter(__savegprlr_26, 0x82BAF320, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r7.u64;
    ctx.r27.u64 = 0;
    fable2_ui_clear_indexed_remove_flag(base, ctx.r26.u32);
    const auto found = SeekForRemove(ctx.r30.u32, ctx.r4.u32, ctx.r29);
    ctx.r3.u64 = 0;
    if (found.matches) {
      ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.r31.u64 = ctx.r28.u64 + 4;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) EraseControlRow();
    }
    Leave(__restgprlr_26, 144);
  }

  void InitializeRegions() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.f31.u64);
    Frame(112);
    ctx.r11.s64 = kFloatPage;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.f31.f64 = fable2_ui_default_indexed_region_scale(base);
    IndexedRegion regions[6];
    fable2_ui_indexed_region_initializers(ctx.r31.u64, regions);
    PPCRegister* scratch[]{&ctx.r10, &ctx.r9, &ctx.r8, &ctx.r7, &ctx.r6, &ctx.r5};
    for (uint32_t index = 0; index < 6; ++index) {
      scratch[index]->s64 = kLabelPage;
      ctx.r3.u64 = regions[index].object;
      ctx.fpscr.disableFlushMode();
      ctx.f1.u64 = ctx.f31.u64;
      ctx.r6.s64 = regions[index].label;
      ctx.r4.u64 = 0;
      Call(ProcessAndGrowAndSerialize_823F99E8, 0x82BACDCC + 24 * index);
    }
    ctx.r3.u64 = ctx.r31.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 + 112 - 24);
    LeaveInline(112, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)     \
  extern "C" REX_FUNC(symbol) {                   \
    if (fable2::functrace::enabled()) {            \
      __imp__##symbol(ctx, base);                 \
      return;                                    \
    }                                            \
    IndexedDataCall{{ctx, base}}.operation();    \
  }
#define UI_CALLEE(symbol)
#include "RustUiIndexedData.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
