#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <bit>
#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiOwnership.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(sub_82BABB50);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(CompareStringsAndReturnValue_82BA8B40);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(sub_82BBDF38);
DECLARE_REX_FUNC(sub_82BE7530);

namespace {

constexpr int64_t kUiTypes = -2112880640;
constexpr int64_t kEmptyText = -2113929216 + 3224;

struct PoolAllocation { uint64_t address, bytes; };
struct BufferRegion { uint32_t address, count, bytes; };
struct BufferGrowth { uint32_t old_capacity, bytes; bool needs_growth; };
struct PoolStringData { uint64_t source; uint16_t length; bool empty_source; };
enum class CompositeLayout { FourByteRecords, QuadAndTriangleRecords, IndexedRecords, LargeAndSmallRecords };
struct CompositeAllocation { uint64_t bytes; uint32_t address, first, second, third; };
struct WidgetTableRange { uint32_t address, count, doubled, bytes; uint64_t end; };
struct WidgetTableCell {
  uint32_t stride, records;
  int64_t scaled_row;
  uint64_t index;
  uint32_t offset, value;
};

extern "C" {
PoolAllocation fable2_ui_pool_array_header(uint8_t*, uint64_t);
void fable2_ui_reset_ui_buffer(uint8_t*, uint32_t);
BufferRegion fable2_ui_begin_ui_buffer_release(uint8_t*, uint32_t, uint32_t, bool);
void fable2_ui_finish_ui_buffer_release(uint8_t*, uint32_t);
WidgetTableRange fable2_ui_widget_table_range(uint8_t*, uint32_t);
WidgetTableRange fable2_ui_begin_widget_table_release(uint8_t*, uint32_t, uint32_t);
WidgetTableRange fable2_ui_widget_table_columns(uint8_t*, uint32_t);
WidgetTableCell fable2_ui_widget_table_cell(uint8_t*, uint32_t, int32_t, uint64_t);
uint32_t fable2_ui_begin_widget_table_owner_release(uint8_t*, uint32_t, uint32_t);
void fable2_ui_finish_widget_table_owner_release(uint8_t*, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_pool_string_release_size(uint8_t*, uint32_t);
void fable2_ui_clear_pool_string(uint8_t*, uint32_t);
void fable2_ui_pool_widget_vtable(uint8_t*, uint32_t, uint32_t);
PoolStringData fable2_ui_pool_string_data(uint8_t*, uint32_t, uint64_t);
void fable2_ui_init_pool_string(uint8_t*, uint32_t, bool);
CompositeAllocation fable2_ui_composite_allocation(uint8_t*, uint32_t, CompositeLayout);
void fable2_ui_release_pool_chain(uint8_t*, uint32_t, void*, bool (*)(void*, uint32_t, uint32_t, uint32_t));
void fable2_ui_release_pool_bank(uint8_t*, uint32_t, void*, bool (*)(void*, uint32_t, BufferRegion));
BufferGrowth fable2_ui_pool_buffer_growth(uint8_t*, uint32_t, int32_t, uint32_t);
BufferRegion fable2_ui_pool_buffer_region(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_set_pool_buffer(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_set_pool_buffer_length(uint8_t*, uint32_t, uint32_t);
}

struct OwnershipCall : fable2::ui::GuestFrame {
  void ReleaseAllocation(uint32_t pool, uint32_t release, uint64_t address, uint64_t bytes) const {
    Call(GetSingleton_82BA8718, pool);
    ctx.r4.u64 = address;
    ctx.r5.u64 = bytes;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void ReleasePrefixedArray() const {
    EnterInline(112, true);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto allocation = fable2_ui_pool_array_header(base, ctx.r3.u64);
      ctx.r30.u64 = allocation.bytes;
      ctx.r31.u64 = allocation.address;
      ReleaseAllocation(0x82BAA480, 0x82BAA48C, ctx.r31.u64, ctx.r30.u64);
    }
    LeaveInline(112, true);
  }

  void ResetArray() const {
    Enter(__savegprlr_28, 0x82BAA178, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r11.u64 = ctx.r4.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    fable2_ui_reset_ui_buffer(base, ctx.r31.u32);
    if (!ctx.cr6.eq) {
      const auto region = fable2_ui_begin_ui_buffer_release(base, ctx.r31.u32 + 32, 20, false);
      ctx.r11.u64 = region.count;
      ctx.r29.u64 = region.address;
      ctx.r10.u64 = ctx.r11.u32 << 2;
      ctx.r28.u64 = ctx.r11.u64 + ctx.r10.u64;
      ReleaseAllocation(0x82BAA1B4, 0x82BAA1C0, ctx.r29.u64, region.bytes);
      fable2_ui_finish_ui_buffer_release(base, ctx.r31.u32 + 32);
    }
    Leave(__restgprlr_28, 128);
  }

  void ReleaseFourByteStorage() const {
    Enter(__savegprlr_29, 0x82BAD6E0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r8.s64 = kUiTypes - 12344;
    REX_STORE_U32(ctx.r31.u32, ctx.r8.u32);
    const auto allocation = fable2_ui_composite_allocation(base, ctx.r31.u32, CompositeLayout::FourByteRecords);
    ctx.r9.u64 = allocation.first;
    ctx.r11.u64 = allocation.second;
    ctx.r10.u64 = ctx.r9.u32 << 1;
    ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.r30.u64 = allocation.address;
    ctx.r29.u64 = allocation.bytes;
    ReleaseAllocation(0x82BAD710, 0x82BAD71C, ctx.r30.u64, ctx.r29.u64);
    ctx.r6.s64 = -2113208320;
    ctx.r5.u64 = ctx.r6.u64 + 2988;
    REX_STORE_U32(ctx.r31.u32, ctx.r5.u32);
    Leave(__restgprlr_29, 112);
  }

  void ReleaseQuadStorage() const {
    Enter(__savegprlr_29, 0x82BAEC98, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r8.s64 = -2113929216 + 6416;
    REX_STORE_U32(ctx.r30.u32, ctx.r8.u32);
    const auto allocation = fable2_ui_composite_allocation(base, ctx.r30.u32, CompositeLayout::QuadAndTriangleRecords);
    ctx.r10.u64 = allocation.first << 1;
    ctx.r9.u64 = allocation.second << 4;
    ctx.r7.u64 = uint64_t{allocation.first} + ctx.r10.u64;
    ctx.r11.u64 = ctx.r7.u32 << 3;
    ctx.r29.u64 = allocation.address;
    ctx.r31.u64 = allocation.bytes;
    ReleaseAllocation(0x82BAECD0, 0x82BAECDC, ctx.r29.u64, ctx.r31.u64);
    ctx.r6.s64 = kUiTypes;
    ctx.r5.u64 = ctx.r6.u64 - 12208;
    REX_STORE_U32(ctx.r30.u32, ctx.r5.u32);
    Leave(__restgprlr_29, 112);
  }

  void DisposeArray() const {
    Enter(__savegprlr_29, 0x82BBC8C0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r4.u64 = 0;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = 0x82BBC8E8;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto allocation = fable2_ui_pool_array_header(base, ctx.r11.u64);
        ctx.r29.u64 = allocation.bytes;
        ctx.r30.u64 = allocation.address;
        ReleaseAllocation(0x82BBC900, 0x82BBC90C, ctx.r30.u64, ctx.r29.u64);
      }
    }
    ctx.r11.u64 = 0;
    REX_STORE_U32(ctx.r31.u32, ctx.r11.u32);
    Leave(__restgprlr_29, 112);
  }

  void ReleaseTableString(PPCRegister& buffer, PPCRegister& bytes, uint32_t pool,
                          uint32_t release) const {
    buffer.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(buffer.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      bytes.u64 = fable2_ui_pool_string_release_size(base, ctx.r31.u32);
      ctx.r11.u64 = bytes.u64 - 1;
      ReleaseAllocation(pool, release, buffer.u64, bytes.u64);
      fable2_ui_clear_pool_string(base, ctx.r31.u32);
    }
  }

  void ReleaseWidgetTableGridColumn() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32);
    ctx.r30.u64 = 0;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    do {
      auto cell = fable2_ui_widget_table_cell(base, ctx.r11.u32, ctx.r30.s32, ctx.r27.u64);
      ctx.r10.u64 = cell.stride;
      ctx.r9.u64 = cell.records;
      ctx.r11.s64 = cell.scaled_row;
      ctx.r8.u64 = cell.index;
      ctx.r7.u64 = cell.offset;
      ctx.r31.u64 = cell.value;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ReleaseTableString(ctx.r29, ctx.r22, 0x82BBCB7C, 0x82BBCB88);
        const uint32_t table = REX_LOAD_U32(ctx.r26.u32);
        cell = fable2_ui_widget_table_cell(base, table, ctx.r30.s32, ctx.r27.u64);
        ctx.r9.u64 = cell.stride;
        ctx.r10.u64 = cell.records;
        ctx.r8.u64 = cell.index;
        ctx.r11.u64 = cell.offset;
        ctx.r31.u64 = cell.value;
        ReleaseAllocation(0x82BBCBB4, 0x82BBCBC0, ctx.r31.u64, 8);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32);
      ++ctx.r30.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r10.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ReleaseWidgetTableColumns() const {
    ctx.r27.u64 = 0;
    const auto columns = fable2_ui_widget_table_columns(base, REX_LOAD_U32(ctx.r26.u32));
    ctx.r25.u64 = columns.address;
    ctx.r9.u64 = columns.address;
    ctx.r11.u64 = columns.bytes;
    ctx.r10.u64 = columns.end;
    ctx.cr6.compare<uint32_t>(ctx.r25.u32, ctx.r10.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ReleaseTableString(ctx.r30, ctx.r29, 0x82BBCAF8, 0x82BBCB04);
        ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32);
        ReleaseAllocation(0x82BBCB18, 0x82BBCB24, ctx.r31.u64, 8);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
      if (ctx.cr6.eq) {
        ReleaseWidgetTableGridColumn();
      }
      ctx.r25.u64 += 12;
      ++ctx.r27.u64;
      const auto current = fable2_ui_widget_table_columns(base, REX_LOAD_U32(ctx.r26.u32));
      ctx.r9.u64 = current.doubled;
      ctx.r11.u64 = current.bytes;
      ctx.r10.u64 = current.end;
      ctx.cr6.compare<uint32_t>(ctx.r25.u32, ctx.r10.u32, ctx.xer);
    }
  }

  void ReleaseWidgetTableRecord() const {
    ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      auto buffer = fable2_ui_begin_ui_buffer_release(base, ctx.r31.u32 + 96, 4, true);
      ctx.r11.u64 = ctx.r31.u64 + 64;
      ctx.r30.u64 = buffer.count;
      ctx.r29.u64 = buffer.address;
      ReleaseAllocation(0x82BBCC20, 0x82BBCC2C, ctx.r29.u64, buffer.bytes);
      fable2_ui_finish_ui_buffer_release(base, ctx.r31.u32 + 96);

      buffer = fable2_ui_begin_ui_buffer_release(base, ctx.r31.u32 + 48, 12, true);
      ctx.r11.u64 = buffer.count;
      ctx.r10.u64 = buffer.count << 1;
      ctx.r30.u64 = buffer.address;
      ctx.r29.u64 = ctx.r11.u64 + ctx.r10.u64;
      ReleaseAllocation(0x82BBCC50, 0x82BBCC5C, ctx.r30.u64, buffer.bytes);
      fable2_ui_finish_ui_buffer_release(base, ctx.r31.u32 + 48);
      ReleaseTableString(ctx.r30, ctx.r29, 0x82BBCC7C, 0x82BBCC88);
      ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32);
      ReleaseAllocation(0x82BBCC9C, 0x82BBCCA8, ctx.r31.u64, 112);
    }
  }

  void ReleaseWidgetTables() const {
    Enter(__savegprlr_22, 0x82BBCA70, 176);
    ctx.r23.u64 = ctx.r3.u64;
    ctx.r24.u64 = ctx.r23.u64 + 4;
    ctx.r28.u64 = 0;
    const auto range = fable2_ui_begin_widget_table_release(base, ctx.r23.u32,
        static_cast<uint32_t>(kUiTypes - 7236));
    ctx.r26.u64 = range.address;
    ctx.r11.u64 = range.address;
    ctx.r9.u64 = range.count;
    ctx.r10.u64 = range.bytes;
    ctx.r8.u64 = range.end;
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r8.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ReleaseWidgetTableColumns();
      ReleaseWidgetTableRecord();
      ctx.r26.u64 += 4;
      const auto current = fable2_ui_widget_table_range(base, ctx.r23.u32);
      ctx.r11.u64 = current.bytes;
      ctx.r10.u64 = current.end;
      ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r10.u32, ctx.xer);
    }
    const auto buffer = fable2_ui_begin_ui_buffer_release(base, ctx.r24.u32 + 32, 4, true);
    ctx.r31.u64 = buffer.count;
    ctx.r30.u64 = buffer.address;
    ReleaseAllocation(0x82BBCCD4, 0x82BBCCE0, ctx.r30.u64, buffer.bytes);
    fable2_ui_finish_ui_buffer_release(base, ctx.r24.u32 + 32);
    ctx.r11.s64 = kUiTypes;
    ctx.r10.s64 = kUiTypes - 7184;
    fable2_ui_pool_widget_vtable(base, ctx.r23.u32, ctx.r10.u32);
    Leave(__restgprlr_22, 176);
  }

  void ReleaseWidgetTableOwner() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2113929216;
    ctx.r10.s64 = ctx.r11.s64 + 12168;
    ctx.r3.u64 = fable2_ui_begin_widget_table_owner_release(base, ctx.r31.u32, ctx.r10.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(sub_82BBDF38, 0x82BB3BF8);
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 584);
      Call(ProcessAndProcessAndProcess47_82BAA458, 0x82BB3C00);
    }
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 524);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r4.u64 = 0;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = 0x82BB3C20;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 524);
      Call(ProcessAndProcessAndProcess47_82BAA458, 0x82BB3C28);
    }
    ctx.r3.u64 = ctx.r31.u64 + 532;
    Call(sub_82BBCA68, 0x82BB3C30);
    ctx.r3.u64 = ctx.r31.u64 + 528;
    Call(sub_82BBC8B8, 0x82BB3C38);
    ctx.r3.u64 = ctx.r31.u64 + 40;
    Call(sub_82BE7530, 0x82BB3C40);
    ctx.r11.s64 = kUiTypes;
    ctx.r10.s64 = -2113208320;
    ctx.r9.s64 = kUiTypes - 12208;
    ctx.r8.s64 = ctx.r10.s64 + 2988;
    fable2_ui_finish_widget_table_owner_release(base, ctx.r31.u32, ctx.r9.u32, ctx.r8.u32);
    LeaveInline(96, false);
  }

  void ReleaseChain(uint32_t offset, uint32_t pool, uint32_t release) const {
    struct Calls {
      const OwnershipCall& owner;
      uint32_t pool, release;
      std::exception_ptr failure;
    } calls{*this, pool, release, {}};
    fable2_ui_release_pool_chain(base, ctx.r31.u32 + offset, &calls,
        [](void* opaque, uint32_t node, uint32_t next, uint32_t bytes) {
          auto& call = *static_cast<Calls*>(opaque);
          auto& ctx = call.owner.ctx;
          ctx.r30.u64 = node;
          ctx.r29.u64 = next;
          ctx.r28.u64 = bytes;
          try {
            call.owner.ReleaseAllocation(call.pool, call.release, node, bytes);
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
          ctx.r11.u64 = ctx.r29.u32;
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
          return true;
        });
    if (calls.failure) {
      std::rethrow_exception(calls.failure);
    }
  }

  void ReleaseIndexedStorage() const {
    Enter(__savegprlr_28, 0x82BAE468, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r7.s64 = kUiTypes - 12040;
    REX_STORE_U32(ctx.r31.u32, ctx.r7.u32);
    const auto allocation = fable2_ui_composite_allocation(base, ctx.r31.u32, CompositeLayout::IndexedRecords);
    ctx.r9.u64 = allocation.second;
    ctx.r10.u64 = allocation.first << 1;
    ctx.r8.u64 = allocation.third;
    ctx.r30.u64 = allocation.address;
    ctx.r11.u64 = uint64_t{allocation.first} + ctx.r10.u64 + ctx.r9.u64;
    ctx.r6.u64 = ctx.r11.u64 + ctx.r8.u64;
    ctx.r29.u64 = allocation.bytes;
    ReleaseAllocation(0x82BAE4A4, 0x82BAE4B0, ctx.r30.u64, ctx.r29.u64);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    ReleaseChain(32, 0x82BAE4CC, 0x82BAE4D8);
    ctx.r11.s64 = -2113208320;
    ctx.r10.u64 = ctx.r11.u64 + 2988;
    REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
    Leave(__restgprlr_28, 128);
  }

  void ReleaseMixedStorage() const {
    Enter(__savegprlr_28, 0x82BC3FB8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r8.s64 = kUiTypes - 5328;
    REX_STORE_U32(ctx.r31.u32, ctx.r8.u32);
    const auto allocation = fable2_ui_composite_allocation(base, ctx.r31.u32, CompositeLayout::LargeAndSmallRecords);
    ctx.r10.u64 = allocation.first << 1;
    ctx.r29.u64 = allocation.address;
    ctx.r9.u64 = allocation.second << 8;
    ctx.r7.u64 = uint64_t{allocation.first} + ctx.r10.u64;
    ctx.r11.u64 = ctx.r7.u32 << 2;
    ctx.r30.u64 = allocation.bytes;
    ReleaseAllocation(0x82BC3FF0, 0x82BC3FFC, ctx.r29.u64, ctx.r30.u64);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    ReleaseChain(24, 0x82BC4018, 0x82BC4024);
    Leave(__restgprlr_28, 128);
  }

  void ReleaseBufferBank() const {
    Enter(__savegprlr_27, 0x82BC4618, 128);
    ctx.r11.u64 = ctx.r3.u64 + 1632;
    ctx.r29.u64 = 7;
    ctx.r31.u64 = ctx.r11.u64 + 192;
    ctx.r30.u64 = 0;
    struct Calls {
      const OwnershipCall& owner;
      std::exception_ptr failure;
    } calls{*this, {}};
    fable2_ui_release_pool_bank(base, ctx.r3.u32, &calls,
        [](void* opaque, uint32_t member, BufferRegion region) {
          auto& call = *static_cast<Calls*>(opaque);
          auto& ctx = call.owner.ctx;
          if (member == 0) {
            ctx.r31.u64 -= 204;
          }
          ctx.r28.u64 = region.count;
          ctx.r27.u64 = region.address;
          try {
            call.owner.ReleaseAllocation(0x82BC4640 + member * 0x24, 0x82BC464C + member * 0x24,
                                         ctx.r27.u64, region.bytes);
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
          if (member == 3) {
            ctx.xer.ca = ctx.r29.u32 > 0;
            --ctx.r29.u64;
            ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
          }
          return true;
        });
    if (calls.failure) {
      std::rethrow_exception(calls.failure);
    }
    Leave(__restgprlr_27, 128);
  }

  void ReleaseEmbeddedArray() const {
    Enter(__savegprlr_28, 0x82BABAF8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kUiTypes;
    ctx.r10.u64 = ctx.r11.u64 - 13332;
    REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
    Call(sub_82BABB50, 0x82BABB10);
    ctx.r30.u64 = 0;
    ctx.r11.u64 = ctx.r31.u64 + 16;
    const auto region = fable2_ui_begin_ui_buffer_release(base, ctx.r31.u32 + 48, 4, true);
    ctx.r29.u64 = region.count;
    ctx.r28.u64 = region.address;
    ReleaseAllocation(0x82BABB28, 0x82BABB34, ctx.r28.u64, region.bytes);
    ctx.r9.s64 = kUiTypes;
    ctx.r8.u64 = ctx.r9.u64 - 13352;
    fable2_ui_finish_ui_buffer_release(base, ctx.r31.u32 + 48);
    REX_STORE_U32(ctx.r31.u32, ctx.r8.u32);
    Leave(__restgprlr_28, 128);
  }

  void GrowArray(uint32_t stride, uint32_t entry, uint32_t pool_allocate, uint32_t allocate,
                 uint32_t clear, uint32_t copy, uint32_t pool_release, uint32_t release) const {
    const bool stores_length = stride != 72;
    const uint32_t frame = stores_length ? 144 : 128;
    Enter(stores_length ? __savegprlr_26 : __savegprlr_27, entry, frame);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    if (stores_length) {
      ctx.r29.u64 = ctx.r5.u64;
    }
    const auto growth = fable2_ui_pool_buffer_growth(base, ctx.r31.u32, ctx.r30.s32, stride);
    ctx.r11.u64 = growth.old_capacity;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
    if (growth.needs_growth) {
      ReallocateArray(stride, growth.bytes, pool_allocate, allocate, clear, copy, pool_release, release);
    }
    if (stores_length) {
      ctx.r11.u64 = ctx.r29.u8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        fable2_ui_set_pool_buffer_length(base, ctx.r31.u32, ctx.r30.u32);
      }
    }
    Leave(stores_length ? __restgprlr_26 : __restgprlr_27, frame);
  }

  void ReallocateArray(uint32_t stride, uint32_t bytes, uint32_t pool_allocate, uint32_t allocate,
                       uint32_t clear, uint32_t copy, uint32_t pool_release, uint32_t release) const {
    const uint32_t shift = stride == 12 ? 1 : 3;
    auto& allocation_bytes = stride == 12 ? ctx.r27 : ctx.r28;
    const bool wide_record = stride == 72;
    auto& allocation = stride == 12 ? ctx.r28 : wide_record ? ctx.r29 : ctx.r27;
    auto& old_address = wide_record ? ctx.r27 : ctx.r26;
    if (stride == 4) {
      ctx.r11.s64 = kUiTypes;
    } else {
      ctx.r11.u64 = ctx.r30.u32 << shift;
      ctx.r10.s64 = kUiTypes;
      ctx.r9.u64 = ctx.r30.u64 + ctx.r11.u64;
    }
    allocation_bytes.u64 = bytes;
    allocation.s64 = kUiTypes - 13456;
    Call(GetSingleton_82BA8718, pool_allocate);
    ctx.r4.u64 = allocation_bytes.u64;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r6.u64 = allocation.u64;
    ctx.r7.u64 = 141;
    Call(ProcessIndexedRegion2_82BA8F18, allocate);
    ctx.r5.u64 = allocation_bytes.u64;
    ctx.r4.u64 = 0;
    allocation.u64 = ctx.r3.u64;
    Call(MemSet_SdkRuntime_82CA3190, clear);
    const auto contents = fable2_ui_pool_buffer_region(base, ctx.r31.u32, 40, stride);
    ctx.r3.u64 = allocation.u64;
    ctx.r4.u64 = contents.address;
    if (stride == 4) {
      ctx.r10.u64 = contents.count;
    } else {
      ctx.r11.u64 = contents.count;
      ctx.r10.u64 = ctx.r11.u32 << shift;
      ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
    }
    ctx.r5.u64 = contents.bytes;
    Call(MemCpy_SdkRuntime_82CA2C60, copy);
    const auto old = fable2_ui_pool_buffer_region(base, ctx.r31.u32, 36, stride);
    if (stride == 4) {
      allocation_bytes.u64 = old.count;
    } else {
      ctx.r11.u64 = old.count;
      ctx.r10.u64 = ctx.r11.u32 << shift;
      allocation_bytes.u64 = ctx.r11.u64 + ctx.r10.u64;
    }
    old_address.u64 = old.address;
    ReleaseAllocation(pool_release, release, old_address.u64, old.bytes);
    fable2_ui_set_pool_buffer(base, ctx.r31.u32, allocation.u32, ctx.r30.u32);
  }

  void AssignIfChanged() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r7.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r6.u64;
    ctx.r3.u64 = ctx.r7.u64;
    Call(CompareStringsAndReturnValue_82BA8B40, 0x82BA8AE8);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r6.u64;
    if (ctx.cr6.eq) {
      const auto source = fable2_ui_pool_string_data(base, ctx.r7.u32, kEmptyText);
      ctx.r5.u64 = source.length;
      ctx.cr6.compare<uint32_t>(source.empty_source ? 0 : source.source, 0, ctx.xer);
      ctx.r11.u64 = source.source;
      ctx.r4.u64 = ctx.r11.u64;
      Call(StringInsert_82BA8850, 0x82BA8B2C);
    }
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void CompareLabel(bool boolean_result, int32_t label, uint32_t entry, uint32_t insert,
                    uint32_t compare, uint32_t pool, uint32_t release) const {
    Enter(__savegprlr_29, entry, 128);
    ctx.r11.u64 = 0;
    ctx.r10.s64 = kUiTypes;
    fable2_ui_init_pool_string(base, ctx.r1.u32 + 80, false);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r10.u64 + label;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(StringInsert_82BA8850, insert);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    Call(CompareStringsAndReturnValue_82BA8B40, compare);
    auto& address = boolean_result ? ctx.r31 : ctx.r30;
    auto& result = boolean_result ? ctx.r30 : ctx.r31;
    address.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    result.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(address.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 86);
      ctx.r29.u64 = ctx.r11.u64 + 1;
      ReleaseAllocation(pool, release, address.u64, ctx.r29.u64);
    }
    if (boolean_result) {
      ctx.r11.u64 = ctx.r30.u8;
      ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
      ctx.r9.u64 = ctx.r10.u32 >> 5;
      ctx.r3.u64 = ctx.r9.u64 ^ 1;
    } else {
      ctx.r3.u64 = result.u64;
    }
    Leave(__restgprlr_29, 128);
  }

  void AssignLabel(uint32_t offset, uint32_t insert, uint32_t assign, uint32_t pool,
                   uint32_t release) const {
    EnterInline(112, true);
    ctx.r31.u64 = 0;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    fable2_ui_init_pool_string(base, ctx.r1.u32 + 80, true);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(StringInsert_82BA8850, insert);
      ctx.r31.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    }
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r30.u64 + offset;
    Call(ProcessAndCompareAndProcess_82BA8AC8, assign);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 86);
      ctx.r30.u64 = ctx.r11.u64 + 1;
      ReleaseAllocation(pool, release, ctx.r31.u64, ctx.r30.u64);
    }
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)        \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    OwnershipCall{{ctx, base}}.operation(__VA_ARGS__);   \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiOwnership.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
