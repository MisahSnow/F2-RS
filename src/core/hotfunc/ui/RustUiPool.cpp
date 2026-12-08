#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include <exception>
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiPool.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(Free_SizeBucketed_Thunk_8221BE68);
DECLARE_REX_FUNC(sub_82BACE60);
DECLARE_REX_FUNC(sub_82BAF038);
DECLARE_REX_FUNC(ToLower_Ascii_821EE9E8);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(AdvanceRanges_82BAA6F0);
DECLARE_REX_FUNC(ProcessAndCompareAndProcess_82BA8AC8);
DECLARE_REX_FUNC(AdvanceRanges2_82BAA7B8);
DECLARE_REX_FUNC(InitializeAndProcess_82BA8CE8);

namespace {

constexpr int64_t kPoolGlobals = -2092171264;
constexpr int64_t kPool = kPoolGlobals - 5536;
constexpr int64_t kExternalRanges = kPoolGlobals - 7176;
constexpr int64_t kExternalTablePage = -2093875200;
constexpr int64_t kExternalTable = kExternalTablePage - 20320;
constexpr int64_t kMemoryCallbacks = -2092367872;
constexpr uint32_t kSizeClasses = 12;
constexpr uint32_t kClassStride = 120;

struct AllocationTotals { uint64_t allocated; uint32_t previous_peak; };
struct ReleaseTotals { uint64_t released, live_after; uint32_t live_before; };
struct SizeClass { uint64_t record; uint32_t index, limit; };
struct AllocatedSlot {
  uint64_t next;
  uint32_t address, stride, comparison_left, comparison_right;
  bool consumed;
};
struct ExternalAllocation { uint64_t slot; uint32_t count, index, inspected; bool found; };
struct ExternalAppend { uint64_t count; uint32_t previous_count, capacity, last_word; bool appended; };
struct PoolStringData { uint64_t source; uint16_t length; bool empty_source; };
struct PoolStringSeparator { int32_t index; uint32_t address; uint8_t last; bool scanned; };
struct PoolStringRemoval { uint64_t prefix, new_length, buffer; uint16_t original_length; };
struct PoolLowerResult { uint32_t index; uint16_t length; uint32_t buffer; };
struct PoolStringAppend { uint64_t required; uint16_t length, capacity; };
struct PoolRegistrySlot { uint32_t offset, previous; bool stopped_at_limit; };
struct RetiringPoolClass { uint64_t bytes; uint32_t width, count, buffer; };
struct PoolCallbacks { uint64_t allocate, warning, release; bool installed; };
struct StringCapacity { uint16_t available; bool needs_growth; };
struct BufferGrowth { uint32_t old_capacity, bytes; bool needs_growth; };
struct BufferRegion { uint32_t address, count, bytes; };

struct PoolWidgetStorage {
  uint32_t buffer, count, prefix;
  uint64_t scaled_prefix, groups, group_bytes, total;
};
struct PoolResizeDiagnostic { uint64_t name, description; uint32_t line; };

extern "C" {
BufferRegion fable2_ui_pool_named_buffer_release(uint8_t*, uint32_t);
void fable2_ui_pool_widget_vtable(uint8_t*, uint32_t, uint32_t);
void fable2_ui_set_pool_buffer_length(uint8_t*, uint32_t, uint32_t);
void fable2_ui_reset_released_pool_buffer(uint8_t*, uint32_t);
uint64_t fable2_ui_prepare_pool_widget_base(uint8_t*, uint64_t);
PoolWidgetStorage fable2_ui_pool_widget_storage(uint8_t*, uint32_t);
void fable2_ui_pool_widget_release_links(uint8_t*, uint32_t, void*,
                                         bool (*)(void*, uint32_t, uint32_t, uint32_t),
                                         void (*)(void*, uint32_t));
uint64_t fable2_ui_pool_widget_from_member(uint64_t);
PoolResizeDiagnostic fable2_ui_pool_resize_diagnostic();
AllocationTotals fable2_ui_count_allocation(uint8_t*, uint32_t, int32_t);
ReleaseTotals fable2_ui_count_release(uint8_t*, uint32_t, int32_t);
SizeClass fable2_ui_pool_class_for_size(uint8_t*, uint64_t, int32_t);
uint32_t fable2_ui_pool_class_for_address(uint8_t*, uint32_t, uint32_t);
AllocatedSlot fable2_ui_take_pool_slot(uint8_t*, uint32_t);
uint32_t fable2_ui_return_pool_slot(uint8_t*, uint32_t, uint32_t);
ExternalAllocation fable2_ui_find_external_allocation(uint8_t*, uint64_t, uint32_t);
uint64_t fable2_ui_remove_external_allocation(uint8_t*, uint32_t);
ExternalAppend fable2_ui_append_external_allocation(uint8_t*, uint32_t, uint32_t);
PoolRegistrySlot fable2_ui_register_pool(uint8_t*, uint32_t, uint32_t);
PoolRegistrySlot fable2_ui_unregister_pool(uint8_t*, uint32_t, uint32_t);
void fable2_ui_reset_pool_class(uint8_t*, uint32_t, bool);
RetiringPoolClass fable2_ui_retiring_pool_class(uint8_t*, uint32_t);
uint64_t fable2_ui_account_pool_storage(uint8_t*, uint32_t, int32_t);
void fable2_ui_clear_pool_accounting(uint8_t*, uint32_t);
PoolCallbacks fable2_ui_install_pool_callbacks(uint8_t*, uint32_t);
uint32_t fable2_ui_pool_init_flag(uint8_t*, uint32_t);
void fable2_ui_clear_pool_string(uint8_t*, uint32_t);
StringCapacity fable2_ui_pool_string_capacity(uint8_t*, uint32_t, int32_t);
uint32_t fable2_ui_measure_pool_string(uint8_t*, uint32_t);
void fable2_ui_set_pool_string_length(uint8_t*, uint32_t, uint16_t);
void fable2_ui_set_pool_string_buffer(uint8_t*, uint32_t, uint32_t, uint16_t);
uint32_t fable2_ui_terminate_pool_string(uint8_t*, uint32_t, uint32_t);
PoolStringData fable2_ui_copy_pool_string_source(uint8_t*, uint32_t, uint32_t, uint64_t);
uint64_t fable2_ui_child_pool_string(uint64_t);
PoolStringSeparator fable2_ui_pool_last_separator(uint8_t*, uint32_t);
uint64_t fable2_ui_pool_string_release_size(uint8_t*, uint32_t);
PoolStringRemoval fable2_ui_pool_remove_prefix(uint8_t*, uint32_t, uint64_t, uint64_t);
PoolLowerResult fable2_ui_lower_pool_string(uint8_t*, uint32_t, void*,
                                            bool (*)(void*, uint32_t, uint32_t, uint16_t, uint8_t, uint8_t*));
PoolStringAppend fable2_ui_prepare_pool_append(uint8_t*, uint32_t, uint64_t);
uint16_t fable2_ui_pool_string_length(uint8_t*, uint32_t);
void fable2_ui_set_pool_append_buffer(uint8_t*, uint32_t, uint32_t, uint16_t, uint16_t);
uint32_t fable2_ui_finish_pool_append(uint8_t*, uint32_t, uint32_t);
void fable2_ui_terminate_pool_buffer(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_pool_copy_size(uint64_t, uint64_t);
BufferGrowth fable2_ui_pool_buffer_growth(uint8_t*, uint32_t, int32_t, uint32_t);
BufferRegion fable2_ui_pool_buffer_region(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_set_pool_buffer(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct PoolCall : fable2::ui::GuestFrame {
  void Dispatch(uint32_t address, uint32_t resume) const {
    ctx.r9.u64 = REX_LOAD_U32(address);
    ctx.ctr.u64 = ctx.r9.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void DestroyNamedBuffer() const {
    Enter(__savegprlr_28, 0x82BABDB8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2112880640;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r9.s64 = ctx.r11.s64 - 13172;
    const auto buffer = fable2_ui_pool_named_buffer_release(base, ctx.r31.u32);
    ctx.r10.u64 = buffer.count;
    ctx.r29.u64 = buffer.address;
    ctx.r28.u64 = buffer.bytes;
    Call(GetSingleton_82BA8718, 0x82BABDE0);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r5.u64 = ctx.r28.u64;
    Call(ProcessIndexedRegion_82BA9068, 0x82BABDEC);
    ctx.r8.s64 = -2112880640;
    ctx.r7.u64 = ctx.r30.u32 & 1;
    ctx.r6.s64 = ctx.r8.s64 - 13180;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    fable2_ui_pool_widget_vtable(base, ctx.r31.u32, ctx.r6.u32);
    ctx.r3.u64 = ctx.r31.u64;
    if (!ctx.cr6.eq) {
      Call(Free_SizeBucketed_Thunk_8221BE68, 0x82BABE0C);
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_28, 128);
  }

  void ResetIndexedBuffers() const {
    Enter(__savegprlr_28, 0x82BAC6F0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r11.u64 = ctx.r4.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    fable2_ui_set_pool_buffer_length(base, ctx.r31.u32, 0);
    const auto buffer = fable2_ui_pool_buffer_region(base, ctx.r31.u32, 36, 8);
    if (!ctx.cr6.eq) {
      ctx.r29.u64 = buffer.count;
      ctx.r28.u64 = buffer.address;
      Call(GetSingleton_82BA8718, 0x82BAC718);
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r5.u64 = buffer.bytes;
      Call(ProcessIndexedRegion_82BA9068, 0x82BAC724);
      fable2_ui_reset_released_pool_buffer(base, ctx.r31.u32);
    } else {
      ctx.r11.u64 = buffer.count;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = buffer.address;
      ctx.r5.u64 = buffer.bytes;
      Call(MemSet_SdkRuntime_82CA3190, 0x82BAC748);
    }
    Leave(__restgprlr_28, 128);
  }

  void DestroyPoolWidgetBase() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r11.u64 = fable2_ui_prepare_pool_widget_base(base, ctx.r31.u64);
    ctx.r10.s64 = -2112880640;
    ctx.r3.u64 = ctx.r31.u64 + 24;
    ctx.r9.s64 = ctx.r10.s64 - 10616;
    Call(sub_82BAF038, 0x82BACEE8);
    ctx.r8.s64 = -2112880640;
    ctx.r7.s64 = ctx.r8.s64 - 12960;
    fable2_ui_pool_widget_vtable(base, ctx.r31.u32, ctx.r7.u32);
    LeaveInline(96, false);
  }

  void DestroyPoolWidget() const {
    Enter(__savegprlr_28, 0x82BACF10, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r8.s64 = -2113929216;
    ctx.r7.s64 = ctx.r8.s64 + 26080;
    ctx.r5.s64 = ctx.r8.s64 + 12488;
    const auto storage = fable2_ui_pool_widget_storage(base, ctx.r31.u32);
    ctx.r10.u64 = storage.prefix;
    ctx.r6.u64 = storage.count;
    ctx.r29.u64 = storage.buffer;
    ctx.r4.u64 = storage.groups;
    ctx.r9.u64 = storage.group_bytes;
    ctx.r11.u64 = storage.scaled_prefix;
    ctx.r30.u64 = storage.total;
    Call(GetSingleton_82BA8718, 0x82BACF58);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r5.u64 = ctx.r30.u64;
    Call(ProcessIndexedRegion_82BA9068, 0x82BACF64);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    struct Walk { const PoolCall& flow; std::exception_ptr failure; } walk{*this, nullptr};
    fable2_ui_pool_widget_release_links(
        base, ctx.r31.u32, &walk,
        [](void* opaque, uint32_t block, uint32_t next, uint32_t bytes) {
          auto& walk = *static_cast<Walk*>(opaque);
          auto& ctx = walk.flow.ctx;
          ctx.r30.u64 = block;
          ctx.r29.u64 = next;
          ctx.r28.u64 = bytes;
          try {
            walk.flow.Call(GetSingleton_82BA8718, 0x82BACF80);
            ctx.r4.u64 = ctx.r30.u64;
            ctx.r5.u64 = ctx.r28.u64;
            walk.flow.Call(ProcessIndexedRegion_82BA9068, 0x82BACF8C);
          } catch (...) {
            walk.failure = std::current_exception();
            return false;
          }
          return true;
        },
        [](void* opaque, uint32_t next) {
          auto& ctx = static_cast<Walk*>(opaque)->flow.ctx;
          ctx.r11.u64 = next;
          ctx.cr6.compare<uint32_t>(next, 0, ctx.xer);
        });
    if (walk.failure) {
      std::rethrow_exception(walk.failure);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BACEB0, 0x82BACFA4);
    Leave(__restgprlr_28, 128);
  }

  void DestroyPoolWidgetFromMember() const {
    ctx.r3.u64 = fable2_ui_pool_widget_from_member(ctx.r3.u64);
    sub_82BACE60(ctx, base);
  }

  void ResizeOrRelease() const {
    Enter(__savegprlr_27, 0x82BB2C48, 128);
    ctx.r31.u64 = ctx.r6.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Call(GetSingleton_82BA8718, 0x82BB2C64);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r29.u64;
      Call(ProcessIndexedRegion_82BA9068, 0x82BB2C70);
      ctx.r3.u64 = 0;
    } else {
      const auto diagnostic = fable2_ui_pool_resize_diagnostic();
      ctx.r11.s64 = -2112880640;
      ctx.r10.s64 = -2112946176;
      ctx.r28.u64 = diagnostic.description;
      ctx.r27.u64 = diagnostic.name;
      Call(GetSingleton_82BA8718, 0x82BB2C90);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r6.u64 = ctx.r31.u64;
      ctx.r7.u64 = ctx.r27.u64;
      ctx.r8.u64 = ctx.r28.u64;
      ctx.r9.u64 = diagnostic.line;
      Call(sub_82BA91C0, 0x82BB2CAC);
    }
    Leave(__restgprlr_27, 128);
  }

  void GetPool() const {
    EnterInline(96, false);
    ctx.r10.s64 = kPoolGlobals;
    const auto state = fable2_ui_pool_init_flag(base, ctx.r10.u32 + 8088);
    ctx.r9.u64 = state & 1;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = state | 1;
      ctx.r9.s64 = kPoolGlobals;
      ctx.r31.s64 = kPool;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess333_82BA8BB0, 0x82BA8754);
      ctx.r8.s64 = -2094333952;
      ctx.r3.u64 = ctx.r8.u64 - 1568;
      Call(ProcessAndAllocateAndProcess2_82CA3700, 0x82BA8760);
      ctx.r3.u64 = ctx.r31.u64;
    } else {
      ctx.r11.s64 = kPoolGlobals;
      ctx.r3.s64 = kPool;
    }
    LeaveInline(96, false);
  }

  void RegisterPool() const {
    constexpr int64_t registry = kMemoryCallbacks + 28564;
    const auto slot = fable2_ui_register_pool(base, static_cast<uint32_t>(registry), static_cast<uint32_t>(kPool));
    ctx.r10.s64 = registry;
    ctx.r11.u64 = slot.offset;
    ctx.r9.u64 = slot.previous;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!slot.stopped_at_limit) {
      ctx.r9.s64 = kPoolGlobals;
      ctx.r8.s64 = kPool;
      return;
    }
    ctx.r8.s64 = registry + 20;
    ctx.r11.s64 = -2093940736;
    ctx.r10.s64 = -2112880640;
    ctx.r3.u64 = 1;
    ctx.r4.s64 = ctx.r10.s64 - 14752;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    ctx.ctr.u64 = ctx.r9.u64;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void InitializePool() const {
    Enter(__savegprlr_27, 0x82BA8BB8, 128);
    ctx.r11.s64 = kPoolGlobals;
    ctx.r29.s64 = 11;
    ctx.r27.s64 = kPool;
    ctx.r30.u64 = 0;
    ctx.r31.s64 = kPool + 36;
    ctx.r28.s64 = kMemoryCallbacks;
    do {
      fable2_ui_reset_pool_class(base, ctx.r31.u32 - 4, false);
      ctx.r11.s64 = -2101673984;
      InitializeClassRanges(20, 0x82BA8C04);
      ctx.r10.s64 = -2101673984;
      InitializeClassRanges(52, 0x82BA8C1C);
      DecrementClassCount(ctx.r29);
      ctx.r31.u64 += kClassStride;
      ctx.r11.u64 = fable2_ui_account_pool_storage(base, ctx.r28.u32, 64);
    } while (!ctx.cr0.lt);

    ctx.r3.u64 = ctx.r27.u64 + 1472;
    Call(InitializeAndProcess_82BA8CE8, 0x82BA8C3C);
    ctx.r31.s64 = 11;
    ctx.r29.u64 = ctx.r27.u64 + 1600;
    do {
      ctx.r3.u64 = ctx.r29.u64;
      Call(InitializeAndProcess_82BA8CE8, 0x82BA8C4C);
      DecrementClassCount(ctx.r31);
      ctx.r29.u64 += 128;
    } while (!ctx.cr0.lt);

    fable2_ui_clear_pool_accounting(base, ctx.r27.u32);
    ctx.r10.s64 = -1;
    ctx.r8.s64 = kMemoryCallbacks;
    const auto callbacks = fable2_ui_install_pool_callbacks(base, ctx.r8.u32);
    ctx.r11.u64 = callbacks.allocate;
    ctx.cr6.compare<uint32_t>(callbacks.installed ? 0 : ctx.r11.u32, 0, ctx.xer);
    if (callbacks.installed) {
      ctx.r10.u64 = callbacks.warning;
      ctx.r9.u64 = callbacks.release;
      ctx.r7.s64 = kMemoryCallbacks;
      ctx.r6.s64 = kMemoryCallbacks;
    }
    ctx.r3.u64 = ctx.r27.u64;
    Call(ProcessAndProcessAndProcess336_82BAA948, 0x82BA8CC0);
    ctx.r5.u64 = 8192;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r27.u64 + 3136;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BA8CD0);
    ctx.r11.u64 = fable2_ui_account_pool_storage(base, ctx.r28.u32, 8192);
    ctx.r3.u64 = ctx.r27.u64;
    Leave(__restgprlr_27, 128);
  }

  void InitializeClassRanges(uint32_t offset, uint32_t resume) const {
    ctx.r5.u64 = 2;
    ctx.r6.s64 = -2101673984 - 28032;
    ctx.r4.u64 = 16;
    ctx.r3.u64 = ctx.r31.u64 + offset;
    Call(ProcessLoopVcall_8221FC28, resume);
  }

  void DecrementClassCount(PPCRegister& remaining) const {
    ctx.xer.ca = remaining.u32 > 0;
    --remaining.u64;
    ctx.cr0.compare<int32_t>(remaining.s32, 0, ctx.xer);
  }

  void DestroyPool() const {
    Enter(__savegprlr_23, 0x82BA8D98, 160);
    ctx.r10.s64 = kMemoryCallbacks + 28564;
    ctx.r25.s64 = kPool;
    ctx.r30.u64 = 0;
    const auto slot = fable2_ui_unregister_pool(base, ctx.r10.u32, ctx.r25.u32);
    if (slot.offset != 0) {
      ctx.r8.u64 = slot.stopped_at_limit ? ctx.r10.u64 + 20 : slot.previous;
    }
    ctx.r9.u64 = slot.previous;
    ctx.r11.s64 = kPoolGlobals;
    ctx.r31.u64 = ctx.r25.u64 + 36;
    ctx.r23.s64 = kMemoryCallbacks;
    ctx.r24.s64 = kExternalRanges;
    do {
      const auto record = fable2_ui_retiring_pool_class(base, ctx.r31.u32 - 4);
      ctx.r11.u64 = record.count;
      ctx.r10.u64 = record.width;
      ctx.r28.u64 = ctx.r31.u64 - 4;
      ctx.r27.u64 = ctx.r31.u64 + 8;
      ctx.r29.u64 = record.buffer;
      ctx.r26.u64 = record.bytes;
      ReleaseClassBuffer(ctx.r29, 0x82BA8E30, 0x82BA8E3C, 0x82BA8E4C);
      fable2_ui_reset_pool_class(base, ctx.r31.u32 - 4, true);
      ctx.r11.u64 = ctx.r25.u64 + 1476;
      ctx.r31.u64 += kClassStride;
      ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);

    ctx.r27.s64 = kMemoryCallbacks;
    ctx.r10.s64 = -1;
    ctx.xer.ca = false;
    ctx.cr0.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    ctx.r11.u64 = fable2_ui_account_pool_storage(base, ctx.r27.u32, -128 * static_cast<int32_t>(kSizeClasses + 1));
    ctx.r29.s64 = 11;
    ctx.r31.u64 = ctx.r25.u64 + 1476;
    do {
      ctx.r31.u64 -= kClassStride;
      const auto record = fable2_ui_retiring_pool_class(base, ctx.r31.u32 - 4);
      ctx.r11.u64 = record.count;
      ctx.r10.u64 = record.width;
      ctx.r28.u64 = record.buffer;
      ctx.r26.u64 = record.bytes;
      ReleaseClassBuffer(ctx.r28, 0x82BA8EC8, 0x82BA8ED4, 0x82BA8EE4);
      DecrementClassCount(ctx.r29);
      fable2_ui_reset_pool_class(base, ctx.r31.u32 - 4, false);
      ctx.r11.u64 = fable2_ui_account_pool_storage(base, ctx.r27.u32, -64);
    } while (!ctx.cr0.lt);
    Leave(__restgprlr_23, 160);
  }

  void ReleaseClassBuffer(const PPCRegister& buffer, uint32_t remove, uint32_t account,
                          uint32_t release) const {
    ctx.cr6.compare<uint32_t>(buffer.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    ctx.r3.u64 = buffer.u64;
    Call(FindInGlobalArray_82BAA5D8, remove);
    ctx.r3.u64 = ctx.r24.u64;
    ctx.r4.u64 = ctx.r26.u64;
    Call(AdvanceRanges2_82BAA7B8, account);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 28556);
    ctx.r3.u64 = buffer.u64;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = release;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Allocate() const {
    Enter(__savegprlr_27, 0x82BA8F20, 128);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r6.u64;
    const auto totals = fable2_ui_count_allocation(base, ctx.r30.u32, ctx.r28.s32);
    const auto size_class = fable2_ui_pool_class_for_size(base, ctx.r30.u64, ctx.r28.s32);
    ctx.r8.u64 = totals.allocated;
    ctx.r9.u64 = totals.previous_peak;
    ctx.r31.u64 = size_class.index;
    ctx.r11.u64 = size_class.record;
    ctx.r10.u64 = size_class.limit;
    if (size_class.index < kSizeClasses) {
      const auto slot = fable2_ui_take_pool_slot(base, ctx.r11.u32);
      ctx.r29.u64 = slot.address;
      ctx.r10.u64 = slot.next;
      if (slot.consumed) {
        ctx.cr6.compare<uint32_t>(slot.comparison_left, slot.comparison_right, ctx.xer);
        ctx.r4.u64 = slot.stride;
        ctx.r3.u64 = ctx.r11.u64 + 24;
        Call(AdvanceRanges_82BAA6F0, 0x82BA9038);
      }
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r30.u64 + 1472;
        Call(AdvanceRanges_82BAA6F0, 0x82BA904C);
        ctx.r11.u64 = ctx.r30.u64 + (ctx.r31.u32 << 7);
        ctx.r3.u64 = ctx.r11.u64 + 1600;
        Call(AdvanceRanges_82BAA6F0, 0x82BA905C);
        ctx.r3.u64 = ctx.r29.u64;
        Leave(__restgprlr_27, 128);
        return;
      }
    } else {
      ctx.cr6.compare<int32_t>(ctx.r31.s32, kSizeClasses, ctx.xer);
    }

    ctx.r6.u64 = ctx.r7.u64;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r28.u64;
    Call(AdvanceAndDispatch_82BAA4A8, 0x82BA8FB0);
    ctx.r7.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r30.u64 + 1536;
    Call(AdvanceRanges_82BAA6F0, 0x82BA8FC0);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, kSizeClasses, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r11.u64 = (ctx.r31.u32 + 13) << 7;
      ctx.r3.u64 = ctx.r30.u64 + ctx.r11.u64;
      Call(AdvanceRanges_82BAA6F0, 0x82BA8FD8);
    }
    ctx.r3.u64 = ctx.r7.u64;
    Leave(__restgprlr_27, 128);
  }

  void Release() const {
    Enter(__savegprlr_27, 0x82BA9070, 128);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ReleaseSlot();
    }
    Leave(__restgprlr_27, 128);
  }

  void ReleaseSlot() const {
    const auto totals = fable2_ui_count_release(base, ctx.r30.u32, ctx.r27.s32);
    ctx.r29.u64 = fable2_ui_pool_class_for_address(base, ctx.r30.u32, ctx.r28.u32);
    ctx.r8.u64 = ctx.r30.u64 + 44 + ctx.r29.u32 * kClassStride;
    ctx.r7.u64 = totals.live_after;
    ctx.r9.u64 = totals.released;
    ctx.r10.u64 = totals.live_before;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, kSizeClasses, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r31.u64 = ctx.r30.u64 + ctx.r29.u32 * kClassStride;
      ctx.r11.u64 = ctx.r31.u64 + 32;
      ctx.r3.u64 = ctx.r11.u64 + 24;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
      Call(AdvanceRanges2_82BAA7B8, 0x82BA9170);
      ctx.r11.u64 = fable2_ui_return_pool_slot(base, ctx.r31.u32 + 32, ctx.r28.u32);
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = ctx.r30.u64 + 1472;
      Call(AdvanceRanges2_82BAA7B8, 0x82BA9188);
      ctx.r11.u64 = ctx.r30.u64 + (ctx.r29.u32 << 7);
      ctx.r3.u64 = ctx.r11.u64 + 1600;
      Call(AdvanceRanges2_82BAA7B8, 0x82BA9198);
      return;
    }

    ctx.r11.u64 = 0;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r28.u64;
    Call(AdvanceRangesDispatch_82BAA570, 0x82BA910C);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r30.u64 + 1536;
    Call(AdvanceRanges2_82BAA7B8, 0x82BA9118);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 1352);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.gt) {
      return;
    }
    const auto size_class = fable2_ui_pool_class_for_size(base, ctx.r30.u64, ctx.r27.s32);
    ctx.r10.u64 = size_class.record;
    ctx.r9.u64 = size_class.limit;
    if (size_class.index >= kSizeClasses) {
      ctx.r11.u64 = size_class.index;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, kSizeClasses, ctx.xer);
      return;
    }
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r9.s32, ctx.xer);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r11.u64 = (size_class.index + 13) << 7;
    ctx.r3.u64 = ctx.r30.u64 + ctx.r11.u64;
    Call(AdvanceRanges2_82BAA7B8, 0x82BA91B4);
  }

  void AllocateExternal() const {
    Enter(__savegprlr_27, 0x82BAA4B0, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kPoolGlobals;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.s64 = kExternalRanges;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    Call(AdvanceRanges_82BAA6F0, 0x82BAA4D4);
    ctx.r10.s64 = kMemoryCallbacks;
    ctx.r3.u64 = ctx.r31.u64;
    Dispatch(ctx.r10.u32 + 28548, 0x82BAA4E8);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.s64 = kExternalTable;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 10244);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 10240);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r6.u64 = uint64_t{ctx.r27.u32} << 32;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
      REX_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
      REX_STORE_U32(ctx.r1.u32 + 88, ctx.r29.u32);
      REX_STORE_U32(ctx.r1.u32 + 92, ctx.r28.u32);
      ctx.r4.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
      ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 88);
      Call(AppendToGlobalArray_82BAA688, 0x82BAA524);
    } else {
      ReportExternalTableFull();
    }
    ctx.r3.u64 = ctx.r30.u64;
    Leave(__restgprlr_27, 160);
  }

  void ReportExternalTableFull() const {
    ctx.r31.s64 = kPoolGlobals;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 - 5548);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      return;
    }
    ctx.r11.s64 = -2093940736;
    ctx.r10.s64 = -2112880640;
    ctx.r3.u64 = 1;
    ctx.r4.u64 = ctx.r10.u64 - 14888;
    Dispatch(ctx.r11.u32 + 19068, 0x82BAA55C);
    ctx.r11.u64 = 1;
    REX_STORE_U8(ctx.r31.u32 - 5548, ctx.r11.u8);
  }

  void ReleaseExternal() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(FindInGlobalArray_82BAA5D8, 0x82BAA598);
      ctx.r11.s64 = kPoolGlobals;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.s64 = kExternalRanges;
      Call(AdvanceRanges2_82BAA7B8, 0x82BAA5A8);
      ctx.r10.s64 = kMemoryCallbacks;
      ctx.r3.u64 = ctx.r31.u64;
      Dispatch(ctx.r10.u32 + 28556, 0x82BAA5BC);
    }
    LeaveInline(112, true);
  }

  void RemoveExternal() const {
    EnterInline(96, false);
    ctx.r31.s64 = kExternalTable;
    const auto allocation = fable2_ui_find_external_allocation(base, ctx.r31.u64, ctx.r3.u32);
    ctx.r10.u64 = allocation.count;
    ctx.r11.u64 = allocation.index;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r9.u64 = allocation.slot;
      ctx.r8.u64 = allocation.inspected;
      if (allocation.found) {
        ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r3.u32, ctx.xer);
        const uint64_t following = allocation.count - allocation.index - 1;
        ctx.r11.u64 = allocation.index * 20;
        ctx.r9.u64 = following + static_cast<uint32_t>(following << 2);
        ctx.r10.u64 = ctx.r31.u64 + 20;
        ctx.r5.u64 = ctx.r9.u32 << 2;
        ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
        ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
        Call(MemMove_SdkRuntime_82CAA2E0, 0x82BAA664);
        ctx.r11.u64 = fable2_ui_remove_external_allocation(base, ctx.r31.u32);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
      }
    }
    LeaveInline(96, false);
  }

  void AddExternal() const {
    REX_STORE_U64(ctx.r1.u32 + 32, ctx.r4.u64);
    REX_STORE_U64(ctx.r1.u32 + 40, ctx.r5.u64);
    ctx.r10.s64 = kExternalTable;
    REX_STORE_U64(ctx.r1.u32 + 48, ctx.r6.u64);
    const auto result = fable2_ui_append_external_allocation(base, ctx.r10.u32, ctx.r1.u32 + 32);
    ctx.r11.u64 = result.count;
    ctx.r9.u64 = result.capacity;
    ctx.cr6.compare<int32_t>(result.previous_count, result.capacity, ctx.xer);
    if (result.appended) {
      ctx.r9.u64 = ctx.r1.u64 + 52;
      ctx.r8.u64 = result.last_word;
      ctx.ctr.u64 = 0;
    }
  }

  void ReleaseString(uint32_t offset, uint32_t pool, uint32_t release) const {
    const uint32_t string = ctx.r31.u32 + offset;
    ctx.r30.u64 = REX_LOAD_U32(string);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(string + 6);
      ctx.r29.u64 = ctx.r11.u64 + 1;
      Call(GetSingleton_82BA8718, pool);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r29.u64;
      Call(ProcessIndexedRegion_82BA9068, release);
      ctx.r11.u64 = 0;
      fable2_ui_clear_pool_string(base, ctx.r31.u32 + offset);
    }
  }

  void ClearString(uint32_t entry, uint32_t pool, uint32_t release, bool returns_receiver) const {
    Enter(__savegprlr_29, entry, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ReleaseString(0, pool, release);
    if (returns_receiver) {
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_29, 112);
  }

  void DestroyStringOwner() const {
    Enter(__savegprlr_29, 0x82BC0CC8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2112880640;
    ctx.r10.u64 = ctx.r11.u64 - 5676;
    REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
    ReleaseString(4, 0x82BC0CF4, 0x82BC0D00);
    Leave(__restgprlr_29, 112);
  }

  void AssignString() const {
    Enter(__savegprlr_25, 0x82BA8858, 144);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    if (ctx.r30.s32 == -1) {
      ctx.r30.u64 = fable2_ui_measure_pool_string(base, ctx.r27.u32);
      ctx.r10.u64 = 0;
    }
    const auto capacity = fable2_ui_pool_string_capacity(base, ctx.r31.u32, ctx.r30.s32);
    ctx.r11.u64 = capacity.available;
    ctx.r29.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r30.s32, ctx.xer);
    if (capacity.needs_growth) {
      GrowString();
    }
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r30.u16;
      ctx.r4.u64 = ctx.r27.u64;
      fable2_ui_set_pool_string_length(base, ctx.r31.u32, ctx.r5.u16);
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BA8924);
      ctx.r11.u64 = fable2_ui_terminate_pool_string(base, ctx.r31.u32, ctx.r30.u32);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_25, 144);
  }

  void GrowString() const {
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r26.u64 = ctx.r11.u64 + 1;
      Call(GetSingleton_82BA8718, 0x82BA88B4);
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r5.u64 = ctx.r26.u64;
      Call(ProcessIndexedRegion_82BA9068, 0x82BA88C0);
      fable2_ui_clear_pool_string(base, ctx.r31.u32);
    }
    ctx.r11.s64 = -2112880640;
    ctx.r10.s64 = -2112880640;
    ctx.r28.u64 = ctx.r11.u64 - 17176;
    ctx.r26.u64 = ctx.r10.u64 - 17072;
    ctx.r25.u64 = ctx.r30.u64 + 1;
    Call(GetSingleton_82BA8718, 0x82BA88E4);
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 110;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BA88F8);
    ctx.r9.u64 = ctx.r30.u16;
    fable2_ui_set_pool_string_buffer(base, ctx.r31.u32, ctx.r3.u32, ctx.r9.u16);
  }

  void ResolveLowercaseSuffix() const {
    Enter(__savegprlr_29, 0x82BBC928, 128);
    ctx.r30.u64 = ctx.r3.u64;
    const auto separator = fable2_ui_pool_last_separator(base, ctx.r4.u32);
    ctx.r31.s64 = separator.index;
    ctx.xer.ca = separator.index >= 0;
    ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    ctx.r11.u64 = separator.address;
    if (separator.scanned) {
      ctx.r10.u64 = separator.last;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, '.', ctx.xer);
    }
    if (ctx.cr0.lt) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_29, 128);
      return;
    }
    ctx.cr6.compare<int32_t>(ctx.r31.s32, -1, ctx.xer);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndInitializeString_82BA8798, 0x82BBC97C);
    const uint32_t temporary = ctx.r1.u32 + 80;
    const auto suffix = fable2_ui_pool_remove_prefix(base, temporary, ctx.r31.u64 + 1, UINT64_MAX);
    ctx.r10.u64 = suffix.original_length;
    ctx.r11.u64 = suffix.prefix;
    ctx.cr6.compare<int32_t>(ctx.r31.s32 + 1, ctx.r10.s32, ctx.xer);
    ctx.r29.u64 = suffix.new_length;
    ctx.r3.u64 = suffix.buffer;
    ctx.r4.u64 = suffix.buffer + suffix.prefix;
    ctx.r5.u64 = ctx.r29.u64;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BBC9A8);
    ctx.r9.u64 = REX_LOAD_U32(temporary);
    ctx.r31.u64 = 0;
    fable2_ui_terminate_pool_buffer(base, ctx.r9.u32, ctx.r29.u32);
    ctx.r7.u64 = fable2_ui_pool_string_length(base, temporary);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      LowerPoolSuffix(temporary);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
    ctx.ctr.u64 = ctx.r10.u64;
    ctx.lr = 0x82BBCA00;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndClearFields_82BA8800, 0x82BBCA0C);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 128);
  }

  void LowerPoolSuffix(uint32_t string) const {
    struct LowerCall { const PoolCall& flow; std::exception_ptr failure; } state{*this, nullptr};
    const auto lowered = fable2_ui_lower_pool_string(
        base, string, &state,
        [](void* opaque, uint32_t index, uint32_t buffer, uint16_t length, uint8_t byte,
           uint8_t* value) {
          auto& call = *static_cast<LowerCall*>(opaque);
          auto& ctx = call.flow.ctx;
          ctx.r31.u64 = index;
          if (index != 0) {
            ctx.r9.u64 = buffer;
            ctx.r6.u64 = length;
            ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r6.s32, ctx.xer);
          }
          ctx.r11.u64 = buffer;
          ctx.r10.u64 = byte;
          ctx.r3.s64 = static_cast<int8_t>(byte);
          try {
            call.flow.Call(ToLower_Ascii_821EE9E8, 0x82BBC9D0);
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
          *value = ctx.r3.u8;
          return true;
        });
    if (state.failure) {
      std::rethrow_exception(state.failure);
    }
    ctx.r9.u64 = lowered.buffer;
    ctx.r31.u64 = lowered.index;
    ctx.r6.u64 = lowered.length;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r6.s32, ctx.xer);
  }

  void SetChildString() const {
    EnterInline(112, true);
    ctx.r31.u64 = 0;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    const uint32_t temporary = ctx.r1.u32 + 80;
    fable2_ui_clear_pool_string(base, temporary);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(StringInsert_82BA8850, 0x82BAA084);
      ctx.r31.u64 = REX_LOAD_U32(temporary);
    }
    ctx.r3.u64 = fable2_ui_child_pool_string(ctx.r30.u64);
    ctx.r11.u64 = ctx.r1.u64 + 80;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BAA0A0);
    }
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r30.u64 = fable2_ui_pool_string_release_size(base, temporary);
      ctx.r11.u64 = ctx.r30.u64 - 1;
      Call(GetSingleton_82BA8718, 0x82BAA0B4);
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r30.u64;
      Call(ProcessIndexedRegion_82BA9068, 0x82BAA0C0);
    }
    LeaveInline(112, true);
  }

  void InitializeChildString() const {
    EnterInline(96, false);
    ctx.r4.u64 = fable2_ui_child_pool_string(ctx.r4.u64);
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndInitializeString_82BA8798, 0x82BAA0F4);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void ReplacePoolStringPrefix() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    const auto separator = fable2_ui_pool_last_separator(base, ctx.r31.u32);
    ctx.r11.s64 = separator.index;
    ctx.xer.ca = separator.index >= 0;
    ctx.cr0.compare<int32_t>(separator.index, 0, ctx.xer);
    if (separator.scanned) {
      ctx.r10.u64 = separator.address;
      ctx.r9.u64 = separator.last;
      ctx.cr6.compare<uint32_t>(separator.last, '.', ctx.xer);
    }
    if (!ctx.cr0.lt) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.s64 = ctx.r11.s64 + 1;
      ctx.r4.u64 = 0;
      Call(EraseByteFromBuffer_82BA8938, 0x82BAA42C);
      ctx.r5.s64 = -1;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BAA43C);
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void InitStringFromPool() const {
    constexpr int64_t empty_text_page = -2113929216;
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0;
    const auto source = fable2_ui_copy_pool_string_source(
        base, ctx.r31.u32, ctx.r4.u32, empty_text_page + 3224);
    ctx.r5.u64 = source.length;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(source.empty_source ? 0 : source.source, 0, ctx.xer);
      if (source.empty_source) {
        ctx.r11.s64 = empty_text_page;
      }
      ctx.r4.u64 = source.source;
      ctx.r3.u64 = ctx.r31.u64;
      Call(StringInsert_82BA8850, 0x82BA87E4);
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void RemoveStringPrefix() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r5.u64;
    const auto removal = fable2_ui_pool_remove_prefix(base, ctx.r30.u32, ctx.r4.u64, ctx.r31.u64);
    ctx.r11.u64 = removal.original_length;
    ctx.r4.u64 = removal.prefix;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, -1, ctx.xer);
    ctx.r31.u64 = removal.new_length;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r3.u64 = removal.buffer;
    ctx.r4.u64 += ctx.r3.u64;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BA8984);
    ctx.r9.u64 = fable2_ui_terminate_pool_string(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r10.u64 = 0;
    ctx.r3.u64 = ctx.r30.u64;
    LeaveInline(112, true);
  }

  void AppendPoolString() const {
    Enter(__savegprlr_23, 0x82BA89B8, 160);
    ctx.r25.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r24.u64 = ctx.r4.u64;
    ctx.cr6.compare<int32_t>(ctx.r25.s32, -1, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r24.u32);
      ctx.r25.u64 = ctx.r11.u64;
      ctx.r10.u64 = 0;
    }
    ctx.cr6.compare<int32_t>(ctx.r25.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      AppendToPoolBuffer();
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_23, 160);
  }

  void AppendToPoolBuffer() const {
    const auto append = fable2_ui_prepare_pool_append(base, ctx.r31.u32, ctx.r25.u64);
    ctx.r11.u64 = append.length;
    ctx.r10.u64 = append.capacity;
    ctx.r30.u64 = append.required;
    ctx.r29.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r10.s32, ctx.xer);
    if (ctx.cr6.gt) {
      GrowAppendedString();
    }
    ctx.r11.u64 = fable2_ui_pool_string_length(base, ctx.r31.u32);
    ctx.r5.u64 = ctx.r25.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BA8AAC);
    ctx.r10.u64 = fable2_ui_finish_pool_append(base, ctx.r31.u32, ctx.r30.u32);
  }

  void GrowAppendedString() const {
    constexpr int64_t pool_files = -2112880640;
    ctx.r11.s64 = pool_files;
    ctx.r10.s64 = pool_files;
    ctx.r28.s64 = pool_files - 17176;
    ctx.r27.s64 = pool_files - 17072;
    ctx.r26.u64 = ctx.r30.u64 + 1;
    Call(GetSingleton_82BA8718, 0x82BA8A28);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 141;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BA8A3C);
    ctx.r26.u64 = fable2_ui_pool_string_length(base, ctx.r31.u32);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r26.u64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BA8A50);
    ctx.r9.u64 = fable2_ui_pool_string_length(base, ctx.r31.u32);
    fable2_ui_terminate_pool_buffer(base, ctx.r28.u32, ctx.r9.u32);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_pool_string_capacity(base, ctx.r31.u32, 0).available;
      ctx.r23.u64 = ctx.r11.u64 + 1;
      Call(GetSingleton_82BA8718, 0x82BA8A70);
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r5.u64 = ctx.r23.u64;
      Call(ProcessIndexedRegion_82BA9068, 0x82BA8A7C);
      fable2_ui_clear_pool_string(base, ctx.r31.u32);
    }
    fable2_ui_set_pool_append_buffer(base, ctx.r31.u32, ctx.r28.u32, ctx.r26.u16, ctx.r30.u16);
  }

  void Resize() const {
    Enter(__savegprlr_27, 0x82BA91C8, 128);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r6.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      AllocateResize(0x82BA9200);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = ctx.r28.u64;
        Call(ProcessIndexedRegion_82BA9068, 0x82BA921C);
        ctx.r3.u64 = 0;
      } else {
        AllocateResize(0x82BA9244);
        ctx.r27.u64 = ctx.r3.u64;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r31.s32, ctx.xer);
        ctx.r5.u64 = fable2_ui_pool_copy_size(ctx.r30.u64, ctx.r31.u64);
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r27.u64;
        Call(MemCpy_SdkRuntime_82CA2C60, 0x82BA9264);
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r29.u64;
        Call(ProcessIndexedRegion_82BA9068, 0x82BA9274);
        ctx.r3.u64 = ctx.r27.u64;
      }
    }
    Leave(__restgprlr_27, 128);
  }

  void AllocateResize(uint32_t resume) const {
    ctx.r11.s64 = -2112880640;
    ctx.r10.s64 = -2112946176;
    ctx.r6.u64 = ctx.r11.u64 - 10856;
    ctx.r5.u64 = ctx.r10.u64 - 6812;
    ctx.r7.u64 = 848;
    ctx.r4.u64 = ctx.r31.u64;
    Call(ProcessIndexedRegion2_82BA8F18, resume);
  }

  void GrowBuffer(uint32_t stride, uint32_t entry, uint32_t pool_allocate, uint32_t allocate,
                  uint32_t clear, uint32_t copy, uint32_t pool_release, uint32_t release) const {
    Enter(__savegprlr_27, entry, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    const auto growth = fable2_ui_pool_buffer_growth(base, ctx.r31.u32, ctx.r30.s32, stride);
    ctx.r11.u64 = growth.old_capacity;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
    if (growth.needs_growth) {
      ctx.r11.s64 = -2112880640;
      ctx.r29.u64 = growth.bytes;
      ctx.r28.u64 = ctx.r11.u64 - 13456;
      Call(GetSingleton_82BA8718, pool_allocate);
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r6.u64 = ctx.r28.u64;
      ctx.r7.u64 = 141;
      Call(ProcessIndexedRegion2_82BA8F18, allocate);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 0;
      ctx.r28.u64 = ctx.r3.u64;
      Call(MemSet_SdkRuntime_82CA3190, clear);

      const auto contents = fable2_ui_pool_buffer_region(base, ctx.r31.u32, 40, stride);
      ctx.r10.u64 = contents.count;
      ctx.r3.u64 = ctx.r28.u64;
      ctx.r4.u64 = contents.address;
      ctx.r5.u64 = contents.bytes;
      Call(MemCpy_SdkRuntime_82CA2C60, copy);
      const auto old = fable2_ui_pool_buffer_region(base, ctx.r31.u32, 36, stride);
      ctx.r29.u64 = old.count;
      ctx.r27.u64 = old.address;
      Call(GetSingleton_82BA8718, pool_release);
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r5.u64 = old.bytes;
      Call(ProcessIndexedRegion_82BA9068, release);
      fable2_ui_set_pool_buffer(base, ctx.r31.u32, ctx.r28.u32, ctx.r30.u32);
    }
    Leave(__restgprlr_27, 128);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)         \
  extern "C" REX_FUNC(symbol) {                          \
    if (fable2::functrace::enabled()) {                   \
      __imp__##symbol(ctx, base);                         \
      return;                                            \
    }                                                    \
    PoolCall{{ctx, base}}.operation(__VA_ARGS__);         \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiPool.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
