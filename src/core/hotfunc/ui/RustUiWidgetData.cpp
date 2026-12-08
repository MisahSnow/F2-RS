#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiWidgetData.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(ProcessAndInitializeAndProcess3_82BBB1C8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess340_82BBDE60);
DECLARE_REX_FUNC(CompareStringsAndReturnValue_82BA8B40);
DECLARE_REX_FUNC(ProcessAndClearFields_82BA8800);
DECLARE_REX_FUNC(sub_82BAA310);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(__savegprlr_14);
DECLARE_REX_FUNC(__restgprlr_14);
DECLARE_REX_FUNC(ProcessAndComputeAndProcess29_82BBA130);
DECLARE_REX_FUNC(EraseByteFromBuffer_82BA8938);
DECLARE_REX_FUNC(ProcessAndInitializeString_82BA8798);
DECLARE_REX_FUNC(ProcessAndComputeLengthAndProcess_82BA89B0);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(Serialize_82CA3EB8);
DECLARE_REX_FUNC(ProcessAndClearIndexedRegion_82BBF648);
DECLARE_REX_FUNC(sub_82BBCD00);
DECLARE_REX_FUNC(__savegprlr_20);
DECLARE_REX_FUNC(__restgprlr_20);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(HashCstring_82188CF0);

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess64_82BBF6D8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess61_82BBC920);
DECLARE_REX_FUNC(ComputeStringHash_82BC5EB0);
DECLARE_REX_FUNC(ProcessApply_8227B7E0);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess341_82BC0E68);

namespace {

constexpr int64_t kWidgetCommandJumpTable = -2101608448 - 4512;
constexpr int64_t kWidgetDisplayScriptPage = -2101608448;
constexpr int64_t kUiStrings = -2113929216;

constexpr int64_t kWidgetTransitionCachePage = -2092171264;
constexpr int64_t kWidgetScriptMessages = -2112880640;

constexpr int64_t kWidgetAssetCallbacks = -2093940736;
struct WidgetDisplayAsset { uint64_t next_top; uint32_t state, asset, slot, previous_top; };
struct WidgetBindingRange { uint64_t last; uint32_t first, count, bytes; };
struct WidgetBindingKey { uint32_t record, key; };
struct WidgetVirtualMethod { uint32_t table, method; };
struct WidgetRemovalNotice { uint32_t method, context; };
struct WidgetBoundsUpdate { std::array<double, 3> floats; std::array<double, 2> comparison; bool seeded; };
struct WidgetBoundsCorners { std::array<double, 3> minimum, maximum; std::array<double, 2> seeds; };
struct WidgetTransformedPoint { std::array<double, 14> floating_registers; };
struct WidgetAssetPath {
  int64_t slash, backslash, last_step;
  uint8_t last_byte;
  bool read_byte, decremented;
};
struct IndexedBufferState { uint32_t storage, capacity, count; };
struct IndexedGrowth { double scale, capacity_float, scaled_capacity; uint64_t reservation; int64_t truncated_capacity; };
struct WidgetTableAppend { uint32_t storage, offset, inserted_count; };
struct WidgetTransitionName { int64_t page; int32_t offset; uint32_t bit; };
struct WidgetTransitionKind { uint32_t match_or_last, kind; bool matched; };

struct WidgetRecordLookup {
  uint64_t cursor;
  uint32_t count, table, record, record_key, index;
  bool found;
};
struct WidgetTransitionGroup { uint32_t table, index, entry, offset; };
struct WidgetVisibility { uint64_t target_flags; uint8_t previous, current; };

extern "C" {
uint32_t fable2_ui_widget_forwarding_member(uint8_t*, uint32_t);
WidgetDisplayAsset fable2_ui_push_widget_display_asset(uint8_t*, uint32_t, uint32_t);
void fable2_ui_clear_widget_display_name(uint8_t*, uint32_t);
void fable2_ui_store_widget_display_resource(uint8_t*, uint32_t, uint32_t);
void fable2_ui_attach_widget_owner(uint8_t*, uint32_t, uint32_t);
void fable2_ui_clear_widget_owner_handlers(uint8_t*, uint32_t);
uint32_t fable2_ui_finish_widget_owner(uint8_t*, uint32_t, uint32_t);
void fable2_ui_store_widget_path_result(uint8_t*, uint32_t, uint8_t);
uint64_t fable2_ui_write_indexed_header(uint8_t*, uint64_t, uint32_t, bool);
WidgetBindingRange fable2_ui_widget_binding_range(uint8_t*, uint32_t);
WidgetBindingKey fable2_ui_widget_binding_key(uint8_t*, uint32_t, uint32_t);
WidgetBindingKey fable2_ui_store_widget_binding_match(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_widget_binding_batch_count(uint8_t*, uint32_t);
uint32_t fable2_ui_widget_binding_batch_root(uint8_t*, uint32_t);
uint8_t fable2_ui_widget_bindings_stopped(uint8_t*, uint32_t);
WidgetVirtualMethod fable2_ui_widget_virtual_method(uint8_t*, uint32_t, uint32_t);
WidgetRemovalNotice fable2_ui_widget_removal_notice(uint8_t*, uint32_t);
uint32_t fable2_ui_widget_owned_resource(uint8_t*, uint32_t);
uint32_t fable2_ui_widget_owner_manager(uint8_t*, uint32_t);
uint32_t fable2_ui_widget_owner_asset(uint8_t*, uint32_t);
WidgetBoundsUpdate fable2_ui_widget_include_point(uint8_t*, uint32_t, uint32_t);
WidgetBoundsCorners fable2_ui_widget_bounds_corners(uint8_t*, uint32_t, uint32_t);
WidgetTransformedPoint fable2_ui_widget_transform_corner(uint8_t*, uint32_t, uint32_t);
void fable2_ui_widget_copy_point(uint8_t*, uint32_t, uint32_t, std::array<double, 3>*);
WidgetAssetPath fable2_ui_widget_asset_path(uint8_t*, uint32_t, uint16_t);
void fable2_ui_initialize_widget_asset_array(uint8_t*, uint32_t, double);
void fable2_ui_initialize_widget_asset_array_bits(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_measure_pool_string(uint8_t*, uint32_t);
double fable2_ui_expand_float(uint32_t);
IndexedBufferState fable2_ui_indexed_buffer_state(uint8_t*, uint32_t);
IndexedGrowth fable2_ui_indexed_growth(uint8_t*, uint32_t, int32_t);
WidgetTableAppend fable2_ui_append_widget_table(uint8_t*, uint32_t, uint32_t);
WidgetTransitionName fable2_ui_widget_transition_name(uint32_t);
void fable2_ui_mark_transition_cached(uint8_t*, uint32_t);
void fable2_ui_store_transition_hash(uint8_t*, uint32_t, uint32_t);
WidgetTransitionKind fable2_ui_store_widget_transition_kind(uint8_t*, uint32_t, uint32_t);
WidgetRecordLookup fable2_ui_find_widget_record(uint8_t*, uint32_t, uint32_t, bool);
WidgetTransitionGroup fable2_ui_widget_transition_group(uint8_t*, uint32_t, uint32_t, bool);
WidgetVisibility fable2_ui_widget_visibility(uint8_t*, uint32_t, bool);
}

struct WidgetDataCall : fable2::ui::GuestFrame {
  void VirtualCall(uint32_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(method);
  }

  void ResolveWidgetBindings() const {
    Enter(__savegprlr_23, 0x82BB3488, 160);
    ctx.r23.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r24.u64 = 0;
    ctx.r11.u64 = fable2_ui_widget_binding_batch_count(base, ctx.r23.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r25.u64 = ctx.r23.u64 + 92;
      do {
        ctx.r11.u64 = fable2_ui_widget_bindings_stopped(base, ctx.r28.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) break;
        ctx.r26.u64 = ctx.r25.u64 - 92;
        ctx.r4.u64 = fable2_ui_widget_binding_batch_root(base, ctx.r26.u32);
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) ResolveWidgetBindingBatch();
        ctx.r11.u64 = fable2_ui_widget_binding_batch_count(base, ctx.r23.u32);
        ++ctx.r24.u64;
        ctx.r25.u64 += 204;
        ctx.cr6.compare<int32_t>(ctx.r24.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    Leave(__restgprlr_23, 160);
  }

  void ResolveWidgetBindingBatch() const {
    const auto root = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 52);
    ctx.r11.u64 = root.table;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r10.u64 = root.method;
    VirtualCall(ctx.r10.u32, 0x82BB34E0);

    const auto primary = fable2_ui_widget_binding_range(base, ctx.r25.u32);
    ctx.r9.u64 = primary.count;
    ctx.r11.u64 = primary.bytes;
    ctx.r30.u64 = primary.first;
    ctx.r8.u64 = primary.last;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r8.u32, ctx.xer);
    ResolveWidgetBindingRange(ctx.r25.u32, 0x82BB3518, 0x82BB3568);

    ctx.r27.u64 = ctx.r26.u64 + 108;
    const uint32_t range = ctx.r27.u32 + 32;
    const auto secondary = fable2_ui_widget_binding_range(base, range);
    ctx.r11.u64 = secondary.bytes;
    ctx.r30.s64 = static_cast<int32_t>(secondary.first);
    ctx.r10.u64 = secondary.last;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    ResolveWidgetBindingRange(range, 0x82BB35F0, 0x82BB3640);
  }

  void ResolveWidgetBindingRange(uint32_t range, uint32_t primary_resume, uint32_t alias_resume) const {
    while (!ctx.cr6.eq) {
      const auto method = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 56);
      const auto binding = fable2_ui_widget_binding_key(base, ctx.r30.u32, 0);
      ctx.r11.u64 = method.table;
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r10.u64 = binding.record;
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r9.u64 = method.method;
      ctx.r4.u64 = binding.key;
      VirtualCall(ctx.r9.u32, primary_resume);
      CommitMatchingWidgetBinding();

      auto alias = fable2_ui_widget_binding_key(base, ctx.r30.u32, 236);
      ctx.r11.u64 = alias.record;
      ctx.r10.u64 = alias.key;
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r31.u64 = 236;
        while (true) {
          ctx.cr6.compare<int32_t>(ctx.r31.s32, 248, ctx.xer);
          if (!ctx.cr6.lt) break;
          const auto next = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 56);
          ctx.r10.u64 = next.table;
          ctx.r5.u64 = ctx.r28.u64;
          ctx.r4.u64 = alias.key;
          ctx.r3.u64 = ctx.r29.u64;
          ctx.r9.u64 = next.method;
          VirtualCall(ctx.r9.u32, alias_resume);
          CommitMatchingWidgetBinding();
          ctx.r31.u64 += 4;
          alias = fable2_ui_widget_binding_key(base, ctx.r30.u32, ctx.r31.u32);
          ctx.r11.u64 = alias.record;
          ctx.r10.u64 = alias.key;
          ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
          if (ctx.cr6.eq) break;
        }
      }

      const auto bounds = fable2_ui_widget_binding_range(base, range);
      ctx.r30.u64 += 4;
      ctx.r11.u64 = bounds.bytes;
      ctx.r10.u64 = bounds.last;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    }
  }

  void CommitMatchingWidgetBinding() const {
    ctx.r8.u64 = ctx.r3.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto result = fable2_ui_store_widget_binding_match(base, ctx.r30.u32, ctx.r28.u32);
      ctx.r11.u64 = result.record;
      ctx.r10.u64 = result.key;
    }
  }

  void ConstructWidgetOwner() const {
    Enter(__savegprlr_26, 0x82BB3A00, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kUiStrings;
    ctx.r3.u64 = ctx.r31.u64 + 8;
    ctx.r10.s64 = kUiStrings + 12168;
    ctx.r30.u64 = ctx.r4.u64;
    REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
    ctx.r26.u64 = ctx.r5.u64;
    Call(ProcessAndInitializeAndProcess3_82BBB1C8, 0x82BB3A24);
    ctx.r3.u64 = ctx.r31.u64 + 40;
    Call(ProcessAndProcessAndProcess343_82BE7460, 0x82BB3A2C);
    ctx.r29.u64 = 0;
    fable2_ui_attach_widget_owner(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r9.s64 = kWidgetScriptMessages;
    ctx.r8.s64 = kWidgetScriptMessages;
    ctx.r30.s64 = kWidgetScriptMessages - 7688;
    ctx.r28.s64 = kWidgetScriptMessages - 7568;
    Call(GetSingleton_82BA8718, 0x82BB3A50);
    ctx.r4.u64 = 160;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r7.u64 = 63;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BB3A64);
    ctx.r7.u64 = ctx.r3.u64;
    ctx.r6.u64 = 322371584;
    ctx.r5.u64 = 160;
    ctx.r27.u64 = 0x1337f1d0;
    ctx.xer.ca = ctx.r7.u32 > 4294967279u;
    ctx.r3.u64 = fable2_ui_write_indexed_header(base, ctx.r7.u64, ctx.r5.u32, false);
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      Call(ProcessAndProcessAndProcess341_82BC0E68, 0x82BB3A88);
    } else {
      ctx.r3.u64 = ctx.r29.u64;
    }

    ctx.r11.s64 = kWidgetScriptMessages;
    REX_STORE_U32(ctx.r31.u32 + 528, ctx.r3.u32);
    ctx.r10.s64 = -2113273856;
    ctx.r9.s64 = kWidgetScriptMessages - 7236;
    ctx.r30.u64 = ctx.r31.u64 + 532;
    REX_STORE_U32(ctx.r31.u32 + 532, ctx.r9.u32);
    ctx.r8.s64 = kWidgetScriptMessages;
    ctx.r7.s64 = -2113208320;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r10.u32 - 16596));
    ctx.r28.u64 = ctx.r30.u64 + 4;
    fable2_ui_initialize_widget_asset_array(base, ctx.r28.u32, ctx.f0.f64);
    ctx.r6.s64 = kWidgetScriptMessages - 7544;
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r5.s64 = ctx.r7.s64 - 6332;
    ctx.r4.u64 = 32;
    Call(Serialize_82CA3EB8, 0x82BB3ADC);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessAndClearIndexedRegion_82BBF648, 0x82BB3AEC);

    ctx.r6.s64 = kWidgetAssetCallbacks;
    fable2_ui_clear_widget_owner_handlers(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r26.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 18812);
    VirtualCall(ctx.r5.u32, 0x82BB3B0C);
    REX_STORE_U32(ctx.r31.u32 + 524, ctx.r3.u32);
    ctx.r4.s64 = kWidgetScriptMessages;
    ctx.r3.s64 = kWidgetScriptMessages;
    ctx.r28.s64 = kWidgetScriptMessages - 10424;
    ctx.r26.s64 = kWidgetScriptMessages - 10316;
    Call(GetSingleton_82BA8718, 0x82BB3B24);
    ctx.r4.u64 = 172;
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 57;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BB3B38);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.u64 = 172;
    ctx.xer.ca = ctx.r11.u32 > 4294967279u;
    ctx.r3.u64 = fable2_ui_write_indexed_header(base, ctx.r11.u64, ctx.r10.u32, false);
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess340_82BBDE60, 0x82BB3B5C);
      ctx.r29.u64 = ctx.r3.u64;
    }
    ctx.r11.u64 = fable2_ui_finish_widget_owner(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_26, 144);
  }

  void ForwardWidgetMemberCall() const {
    Enter(__savegprlr_29, 0x82BB4608, 112);
    ctx.r11.u64 = fable2_ui_widget_forwarding_member(base, ctx.r3.u32);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      CallWidgetDisplayMethod(ctx.r11.u64, 56, 0x82BB4638);
      const auto viewport = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 32);
      ctx.r9.u64 = viewport.table;
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r8.u64 = viewport.method;
      VirtualCall(ctx.r8.u32, 0x82BB4654);
    }
    Leave(__restgprlr_29, 112);
  }

  void CreateWidgetDisplay() const {
    Enter(__savegprlr_25, 0x82BB3E90, 160);
    ctx.r25.u64 = 0;
    ctx.r11.s64 = kUiStrings;
    ctx.r26.u64 = 0;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    fable2_ui_clear_widget_display_name(base, ctx.r1.u32 + 88);
    ctx.r29.s64 = kUiStrings + 3224;
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(StringInsert_82BA8850, 0x82BB3EC8);
      ctx.r26.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
      ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    }
    ctx.r4.u64 = ctx.cr6.eq ? ctx.r29.u64 : ctx.r26.u64;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r28.u64 + 40;
    Call(ProcessAndProcessAndProcess108_82BE75D8, 0x82BB3EEC);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      InitializeWidgetDisplay();
      InstallWidgetDisplay();
    }
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 94);
      ReleaseWidgetPathString(ctx.r26.u64, ctx.r30, ctx.r11.u64, 0x82BB41B8, 0x82BB41C4);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_25, 160);
  }

  void InitializeWidgetDisplay() const {
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    ctx.r4.u64 = ctx.cr6.eq ? ctx.r29.u64 : ctx.r26.u64;
    CallWidgetDisplayMethod(ctx.r31.u64, 72, 0x82BB3F1C);
    ctx.r9.s64 = kWidgetAssetCallbacks;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 18816);
    VirtualCall(ctx.r8.u32, 0x82BB3F30);

    const auto script = fable2_ui_widget_virtual_method(base, ctx.r31.u32, 16);
    ctx.r7.u64 = script.table;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r6.u64 = script.method;
    VirtualCall(ctx.r6.u32, 0x82BB3F4C);
    NotifyWidgetDisplayOwner(2, 0x82BB3F70);

    ctx.r3.u64 = ctx.r28.u64 + 532;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    Call(ProcessAndProcessAndProcess64_82BBF6D8, 0x82BB3F7C);
    const auto property = fable2_ui_push_widget_display_asset(base, ctx.r28.u32, ctx.r30.u32);
    ctx.r9.u64 = property.asset;
    ctx.r10.s64 = kWidgetScriptMessages;
    ctx.r30.u64 = property.state;
    ctx.r8.u64 = property.slot;
    ctx.r11.u64 = property.previous_top;
    ctx.r7.u64 = property.next_top;
    SetWidgetDisplayScriptField(-6680, 0x82BB3FB4);
    ctx.r6.s64 = kWidgetDisplayScriptPage;
    PushWidgetDisplayScriptCallback(-3088, 0x82BB3FC8);
    SetWidgetDisplayScriptField(-6668, 0x82BB3FDC);
    PushWidgetDisplayScriptCallback(-2856, 0x82BB3FF0);
    SetWidgetDisplayScriptField(-6648, 0x82BB4004);

    ctx.r11.s64 = kWidgetAssetCallbacks;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 18820);
    VirtualCall(ctx.r10.u32, 0x82BB4018);
    fable2_ui_store_widget_display_resource(base, ctx.r31.u32, ctx.r3.u32);
  }

  void SetWidgetDisplayScriptField(int32_t name, uint32_t resume) const {
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.s64 = -10002;
    ctx.r5.s64 = kWidgetScriptMessages + name;
    Call(ComputeStringHash_82BC5EB0, resume);
  }

  void PushWidgetDisplayScriptCallback(int32_t function, uint32_t resume) const {
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = 0;
    ctx.r4.s64 = kWidgetDisplayScriptPage + function;
    Call(ProcessApply_8227B7E0, resume);
  }

  void NotifyWidgetDisplayOwner(uint32_t event, uint32_t resume) const {
    const auto notice = fable2_ui_widget_removal_notice(base, ctx.r28.u32);
    ctx.r11.u64 = notice.method;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r6.u64 = notice.context;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = event;
    VirtualCall(ctx.r11.u32, resume);
  }

  void CallWidgetDisplayMethod(uint64_t object, uint32_t slot, uint32_t resume) const {
    const auto method = fable2_ui_widget_virtual_method(base, static_cast<uint32_t>(object), slot);
    ctx.r11.u64 = method.table;
    ctx.r3.u64 = object;
    ctx.r10.u64 = method.method;
    VirtualCall(ctx.r10.u32, resume);
  }

  void InstallWidgetDisplay() const {
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    ctx.r4.u64 = ctx.cr6.eq ? ctx.r29.u64 : ctx.r26.u64;
    fable2_ui_clear_widget_display_name(base, ctx.r1.u32 + 80);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(StringInsert_82BA8850, 0x82BB404C);
    }
    ctx.r27.u64 = ctx.r28.u64 + 528;
    ctx.r29.u64 = ctx.r25.u64;
    ctx.r30.u64 = ctx.r27.u64;
    FindWidgetDisplayAdapter();

    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndClearFields_82BA8800, 0x82BB409C);
    ctx.r11.u64 = ctx.r30.u32 & 0xff;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      CallWidgetDisplayMethod(ctx.r28.u64, 32, 0x82BB41A0);
      ctx.r31.u64 = ctx.r25.u64;
      return;
    }

    const uint32_t manager = fable2_ui_widget_owner_manager(base, ctx.r28.u32);
    CallWidgetDisplayMethod(manager, 4, 0x82BB40C0);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64;
      CallWidgetDisplayMethod(ctx.r28.u64, 32, 0x82BB4168);
      ctx.r9.s64 = kWidgetAssetCallbacks;
      ctx.r8.s64 = kWidgetScriptMessages;
      ctx.r31.u64 = ctx.r25.u64;
      ctx.r4.s64 = kWidgetScriptMessages - 10292;
      ctx.r3.u64 = 2;
      ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 19068);
      VirtualCall(ctx.r7.u32, 0x82BB4188);
      return;
    }

    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 476);
    CallWidgetDisplayMethod(ctx.r3.u64, 8, 0x82BB40DC);
    ctx.r3.u64 = fable2_ui_widget_owned_resource(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) CallWidgetDisplayMethod(ctx.r3.u64, 8, 0x82BB40F8);
    NotifyWidgetDisplayOwner(0, 0x82BB411C);
  }

  void FindWidgetDisplayAdapter() const {
    ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndProcessAndProcess61_82BBC920, 0x82BB4074);
    } else {
      ctx.r3.u64 = ctx.r25.u64;
    }
    ctx.r11.u64 = ctx.r3.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ++ctx.r29.u64;
      ctx.r30.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 1, ctx.xer);
    } else {
      ctx.r11.u64 = (ctx.r29.u32 << 2) & 0xfffffffcu;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r1.u64 + 80;
        CallWidgetDisplayMethod(ctx.r3.u64, 12, 0x82BB4148);
        ctx.r30.u64 = ctx.r3.u64;
        return;
      }
    }
    ctx.r30.u64 = ctx.r25.u64;
  }

  void LoadWidgetFromPath() const {
    Enter(__savegprlr_25, 0x82BB3C78, 176);
    ctx.r31.u64 = 0;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r31.u64;
    REX_STORE_U16(ctx.r1.u32 + 86, ctx.r31.u16);
    ctx.r26.u64 = ctx.r5.u64;
    REX_STORE_U16(ctx.r1.u32 + 84, ctx.r31.u16);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r28.u32);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(StringInsert_82BA8850, 0x82BB3CAC);
      ctx.r28.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    }
    CompareWidgetPathSuffix(-10300, 96, 0x82BB3CD0, 0x82BB3CE0, 0x82BB3CE8);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 96);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U16(ctx.r1.u32 + 102);
      ctx.r30.u64 = ctx.r11.u64;
      ctx.r11.u64 = ctx.r10.u64;
      ReleaseWidgetPathString(ctx.r30.u64, ctx.r25, ctx.r11.u64, 0x82BB3D0C, 0x82BB3D18);
      REX_STORE_U16(ctx.r1.u32 + 102, ctx.r31.u16);
      REX_STORE_U16(ctx.r1.u32 + 100, ctx.r31.u16);
      REX_STORE_U32(ctx.r1.u32 + 96, ctx.r31.u32);
    }
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 94);
      ReleaseWidgetPathString(ctx.r30.u64, ctx.r25, ctx.r11.u64, 0x82BB3D3C, 0x82BB3D48);
    }
    ctx.r11.u64 = ctx.r29.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      SetWidgetPathArgument();
      ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32);
      ctx.r3.u64 = ctx.r27.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
      VirtualCall(ctx.r10.u32, 0x82BB3D80);
      ctx.r9.u64 = 1;
      ctx.r31.u64 = ctx.r3.u64;
      fable2_ui_store_widget_path_result(base, ctx.r26.u32, ctx.r9.u8);
    } else {
      CompareWidgetPathSuffix(-10296, 104, 0x82BB3DB0, 0x82BB3DC0, 0x82BB3DC8);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r1.u64 + 104;
      Call(ProcessAndClearFields_82BA8800, 0x82BB3DD4);
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(ProcessAndClearFields_82BA8800, 0x82BB3DDC);
      ctx.r10.u64 = ctx.r30.u8;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        SetWidgetPathArgument();
        ctx.r3.u64 = fable2_ui_widget_owner_asset(base, ctx.r27.u32);
        Call(sub_82BBE220, 0x82BB3E08);
        fable2_ui_store_widget_path_result(base, ctx.r26.u32, ctx.r31.u8);
      }
    }
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 86);
      ReleaseWidgetPathString(ctx.r28.u64, ctx.r30, ctx.r11.u64, 0x82BB3E20, 0x82BB3E2C);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_25, 176);
  }

  void SetWidgetPathArgument() const {
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kUiStrings;
      ctx.r4.s64 = kUiStrings + 3224;
    } else {
      ctx.r4.u64 = ctx.r28.u64;
    }
  }

  void CompareWidgetPathSuffix(int32_t name, uint32_t extension, uint32_t insert,
                               uint32_t split, uint32_t compare) const {
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
    ctx.r11.s64 = kWidgetScriptMessages;
    REX_STORE_U16(ctx.r1.u32 + 92, ctx.r31.u16);
    ctx.r5.s64 = -1;
    REX_STORE_U16(ctx.r1.u32 + 94, ctx.r31.u16);
    ctx.r4.s64 = kWidgetScriptMessages + name;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(StringInsert_82BA8850, insert);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + extension;
    ctx.r30.u64 = ctx.r1.u64 + 88;
    Call(sub_82BAA310, split);
    ctx.r4.u64 = ctx.r30.u64;
    Call(CompareStringsAndReturnValue_82BA8B40, compare);
  }

  void ReleaseWidgetPathString(uint64_t pointer, PPCRegister& bytes, uint64_t capacity,
                                uint32_t lookup, uint32_t release) const {
    bytes.u64 = capacity + 1;
    Call(GetSingleton_82BA8718, lookup);
    ctx.r4.u64 = pointer;
    ctx.r5.u64 = bytes.u64;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void InitializeWidgetArray() const {
    EnterInline(96, false);
    ctx.r10.s64 = -2113273856;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    ctx.fpscr.disableFlushMode();
    const uint32_t growth = REX_LOAD_U32(ctx.r10.u32 - 16596);
    ctx.f0.f64 = fable2_ui_expand_float(growth);
    fable2_ui_initialize_widget_asset_array_bits(base, ctx.r31.u32, growth);
    ctx.r11.s64 = -2113208320;
    if (ctx.cr6.eq) ctx.r6.s64 = ctx.r11.s64 - 6344;
    ctx.r4.u64 = 32;
    ctx.r5.s64 = ctx.r11.s64 - 6332;
    ctx.r3.u64 = ctx.r31.u64;
    Call(Serialize_82CA3EB8, 0x82BB2D0C);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndClearIndexedRegion_82BBF648, 0x82BB2D1C);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void LoadOwnedWidgetAsset() const {
    ctx.r3.u64 = fable2_ui_widget_owner_asset(base, ctx.r3.u32);
    sub_82BBE220(ctx, base);
  }

  void RemoveOwnedWidget() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    const auto notification = fable2_ui_widget_removal_notice(base, ctx.r30.u32);
    ctx.r11.u64 = notification.method;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = notification.context;
      ctx.r5.u64 = 0;
      ctx.r3.u64 = 1;
      VirtualCall(ctx.r11.u32, 0x82BB420C);
    }
    ctx.r3.u64 = fable2_ui_widget_owned_resource(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto trigger = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 12);
      ctx.r11.u64 = trigger.table;
      ctx.r10.u64 = trigger.method;
      VirtualCall(ctx.r10.u32, 0x82BB4228);
    }
    ctx.r3.u64 = fable2_ui_widget_owner_manager(base, ctx.r30.u32);
    ctx.r4.u64 = ctx.r31.u64;
    const auto unregister = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 8);
    ctx.r11.u64 = unregister.table;
    ctx.r10.u64 = unregister.method;
    VirtualCall(ctx.r10.u32, 0x82BB4240);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64 + 40;
    Call(sub_82BE76A8, 0x82BB424C);
    LeaveInline(112, true);
  }

  void FindWidgetParent() const {
    Enter(__savegprlr_29, 0x82BB3370, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r5.u64 = 1;
    CallWidgetManagerMethod(76, 0x82BB3390);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r29.u64 = 0;
      do {
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r30.u64;
        CallWidgetManagerMethod(88, 0x82BB33C4);
        ctx.r31.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r5.u64 = 1;
          ctx.r4.u64 = ctx.r31.u64;
          ctx.r3.u64 = ctx.r30.u64;
          CallWidgetManagerMethod(76, 0x82BB33EC);
          ctx.r9.u64 = ctx.r3.u8;
          ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) ctx.r29.u64 = ctx.r31.u64;
        }
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      } while (ctx.cr6.eq);
      ctx.r3.u64 = ctx.r29.u64;
    } else {
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_29, 112);
  }

  void CallWidgetManagerMethod(uint32_t slot, uint32_t resume) const {
    const auto next = fable2_ui_widget_virtual_method(base, ctx.r30.u32, slot);
    ctx.r11.u64 = next.table;
    ctx.r10.u64 = next.method;
    VirtualCall(ctx.r10.u32, resume);
  }

  void IncludeWidgetPoint() const {
    ctx.fpscr.disableFlushMode();
    ctx.r11.u64 = ctx.r3.u64 + 12;
    const auto bounds = fable2_ui_widget_include_point(base, ctx.r3.u32, ctx.r4.u32);
    ctx.r10.u64 = bounds.seeded;
    if (bounds.seeded) {
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
      ctx.f12.f64 = bounds.floats[2];
    } else {
      ctx.cr6.compare(bounds.comparison[0], bounds.comparison[1]);
    }
    ctx.f0.f64 = bounds.floats[0];
    ctx.f13.f64 = bounds.floats[1];
  }

  void TransformWidgetBounds() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(224);
    ctx.r11.s64 = -2113273856;
    ctx.r7.u64 = ctx.r3.u64;
    ctx.r10.s64 = ctx.r11.s64 - 8700;
    ctx.r9.u64 = ctx.r4.u64;
    ctx.r5.u64 = ctx.r7.u64 + 12;
    ctx.r8.u64 = ctx.r1.u64 + 120;
    ctx.r6.u64 = 8;
    ctx.fpscr.disableFlushMode();
    const auto input = fable2_ui_widget_bounds_corners(base, ctx.r7.u32, ctx.r1.u32);
    ctx.f0.f64 = input.seeds[0];
    ctx.f13.f64 = input.seeds[1];
    ctx.f12.f64 = input.minimum[0];
    ctx.f9.f64 = input.minimum[1];
    ctx.f8.f64 = input.minimum[2];
    ctx.f7.f64 = input.maximum[0];
    ctx.f10.f64 = input.maximum[1];
    ctx.f11.f64 = input.maximum[2];
    const std::array floating_registers{
        &ctx.f0, &ctx.f1, &ctx.f2, &ctx.f3, &ctx.f4, &ctx.f5, &ctx.f6,
        &ctx.f7, &ctx.f8, &ctx.f9, &ctx.f10, &ctx.f11, &ctx.f12, &ctx.f13,
    };
    do {
      ctx.fpscr.disableFlushMode();
      ctx.r4.u64 = ctx.r8.u64 - 8;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      const auto corner = fable2_ui_widget_transform_corner(base, ctx.r9.u32, ctx.r4.u32);
      for (unsigned i = 0; i < floating_registers.size(); ++i) {
        floating_registers[i]->f64 = corner.floating_registers[i];
      }
      Call(ProcessAndCopyFloats_82BB42A0, 0x82BB44E4);
      ctx.xer.ca = ctx.r6.u32 > 0;
      --ctx.r6.u64;
      ctx.cr0.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      ctx.r8.u64 += 12;
    } while (!ctx.cr0.eq);

    FinishWidgetBounds(ctx.r7.u32, 80);
    FinishWidgetBounds(ctx.r5.u32, 92);
    ctx.r1.u64 += 224;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void FinishWidgetBounds(uint32_t output, uint32_t offset) const {
    ctx.r11.u64 = ctx.r1.u64 + offset;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, output, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      std::array<double, 3> point;
      fable2_ui_widget_copy_point(base, output, ctx.r11.u32, &point);
      ctx.f0.f64 = point[0];
      ctx.f13.f64 = point[1];
      ctx.f12.f64 = point[2];
    }
  }

  void LoadWidgetAsset() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_14, 0x82BBE228);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 160, ctx.f31.u64);
    ctx.r12.u64 = REX_LOAD_U64(ctx.r1.u32 - 4096);
    ctx.r12.u64 = REX_LOAD_U64(ctx.r1.u32 - 8192);
    Frame(8544);
    ctx.r16.u64 = ctx.r3.u64;
    OpenWidgetAssetStream();
    LoadWidgetAssetResources();
    LoadWidgetAssetTransitions();
    CloseWidgetAssetStream();
    ctx.r1.u64 += 8544;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 160);
    __restgprlr_14(ctx, base);
  }

  void OpenWidgetAssetStream() const {
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.r26.u64 = 0;
    ctx.r18.u64 = ctx.r26.u64;
    REX_STORE_U16(ctx.r1.u32 + 116, ctx.r26.u16);
    REX_STORE_U16(ctx.r1.u32 + 118, ctx.r26.u16);
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r18.u32);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    ctx.r30.u64 = ctx.r11.u32;
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 112;
      Call(StringInsert_82BA8850, 0x82BBE284);
      ctx.r18.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    }
    const auto path = fable2_ui_widget_asset_path(base, ctx.r18.u32, REX_LOAD_U16(ctx.r1.u32 + 116));
    if (path.read_byte) ctx.r9.u64 = path.last_byte;
    if (path.decremented) {
      ctx.xer.ca = path.last_step >= 0;
      ctx.cr0.compare<int32_t>(path.last_step, 0, ctx.xer);
    }
    ctx.r10.s64 = path.backslash;
    ctx.cr6.compare<int32_t>(path.slash, path.backslash, ctx.xer);
    ctx.r11.s64 = ctx.cr6.gt ? path.slash : path.backslash;

    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r1.u64 + 128;
    ctx.r31.u64 = ctx.r11.u64 + 1;
    Call(ProcessAndInitializeString_82BA8798, 0x82BBE2F0);
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r1.u64 + 120;
    Call(ProcessAndInitializeString_82BA8798, 0x82BBE2FC);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 128;
    Call(EraseByteFromBuffer_82BA8938, 0x82BBE30C);
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + 120;
    Call(EraseByteFromBuffer_82BA8938, 0x82BBE31C);

    ctx.r10.s64 = kWidgetScriptMessages;
    ctx.r11.u64 = 1;
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r26.u32);
    ctx.r9.s64 = kWidgetScriptMessages - 5636;
    REX_STORE_U8(ctx.r1.u32 + 88, ctx.r11.u8);
    ctx.r4.u64 = ctx.r1.u64 + 120;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
    ctx.r3.u64 = ctx.r1.u64 + 160;
    REX_STORE_U8(ctx.r1.u32 + 89, ctx.r11.u8);
    Call(ProcessAndInitializeString_82BA8798, 0x82BBE344);
    ctx.r11.s64 = kUiStrings;
    ctx.r20.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
    ctx.r21.s64 = kUiStrings + 3224;
    ctx.r5.u64 = REX_LOAD_U16(ctx.r1.u32 + 132);
    ctx.cr6.compare<uint32_t>(ctx.r20.u32, 0, ctx.xer);
    ctx.r4.u64 = ctx.cr6.eq ? ctx.r21.u64 : ctx.r20.u64;
    ctx.r3.u64 = ctx.r1.u64 + 160;
    Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BBE36C);
    ctx.r31.u64 = ctx.r21.u64;
    ctx.r14.u64 = REX_LOAD_U32(ctx.r1.u32 + 160);
    ctx.cr6.compare<uint32_t>(ctx.r14.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r31.u64 = ctx.r14.u64;

    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
    VirtualCall(ctx.r10.u32, 0x82BBE394);
    ctx.r9.s64 = kWidgetAssetCallbacks;
    ctx.r8.s64 = -2113273856;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = ctx.r8.s64 + 11936;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 19048);
    VirtualCall(ctx.r7.u32, 0x82BBE3B0);

    ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r3.u32);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r1.u64 + 100;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
    VirtualCall(ctx.r11.u32, 0x82BBE3D0);
    ctx.r8.u64 = REX_LOAD_U8(ctx.r1.u32 + 100);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r5.u64 = 4;
    ctx.r7.u64 = std::countl_zero(ctx.r8.u32);
    ctx.r4.u64 = ctx.r1.u64 + 144;
    ctx.r6.u64 = ctx.r8.u32 == 0;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = ctx.r6.u64 ^ 1;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
    REX_STORE_U8(ctx.r1.u32 + 89, ctx.r10.u8);
    VirtualCall(ctx.r11.u32, 0x82BBE400);
  }

  void LoadWidgetAssetResources() const {
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 144);
    ctx.r11.s64 = kWidgetScriptMessages;
    ctx.r15.u64 = REX_LOAD_U32(ctx.r1.u32 + 120);
    ctx.r25.s64 = kWidgetAssetCallbacks;
    ctx.r24.u64 = ctx.r26.u64;
    ctx.r17.s64 = kWidgetScriptMessages - 6952;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r11.s64 = kWidgetScriptMessages;
    ctx.r22.u64 = REX_LOAD_U16(ctx.r1.u32 + 124);
    ctx.r10.s64 = kWidgetScriptMessages;
    ctx.r9.s64 = kWidgetScriptMessages;
    ctx.r29.u64 = ctx.r16.u64 + 8;
    ctx.r23.s64 = kWidgetScriptMessages - 6820;
    ctx.r28.s64 = kWidgetScriptMessages - 15140;
    ctx.r27.s64 = kWidgetScriptMessages - 6844;
    do {
      AllocateWidgetAssetRecord(16, ctx.r27.u64, 165, 0x82BBE444, 0x82BBE458);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.r5.u64 = 4;
      ctx.r4.u64 = ctx.r1.u64 + 92;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      REX_STORE_U32(ctx.r30.u32 + 8, ctx.r26.u32);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      VirtualCall(ctx.r10.u32, 0x82BBE47C);
      DecodeWidgetAssetBytes(92, 192, ctx.r9, 0x82BBE498);
      HashWidgetAssetName(ctx.r30.u32 + 4, 0x82BBE4A0);
      ReadWidgetAssetWord(92, ctx.r8, ctx.r7, 0x82BBE4C0);
      DecodeWidgetAssetBytes(92, 192, ctx.r11, 0x82BBE4DC);
      HashWidgetAssetName(ctx.r30.u32, 0x82BBE4E4);
      ReadWidgetAssetWord(96, ctx.r10, ctx.r9, 0x82BBE504);
      DecodeWidgetAssetBytes(96, 4288, ctx.r8, 0x82BBE520);
      LoadWidgetAssetResourcePath();
      ReserveWidgetAssetArray(ctx.r29.u64, 104, 168, 0x82BBE60C);
      ++ctx.r24.u64;
      const auto record = fable2_ui_append_widget_table(base, ctx.r29.u32, ctx.r30.u32);
      ctx.r10.u64 = record.storage;
      ctx.r9.u64 = record.offset;
      ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 144);
      ctx.r11.u64 = record.inserted_count;
      ctx.r7.u64 = ctx.r11.u64 + 1;
      ctx.cr6.compare<int32_t>(ctx.r24.s32, ctx.r8.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void LoadWidgetAssetResourcePath() const {
    AllocateWidgetAssetRecord(8, ctx.r28.u64, 181, 0x82BBE524, 0x82BBE538);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r22.u16;
      REX_STORE_U32(ctx.r31.u32, ctx.r26.u32);
      REX_STORE_U16(ctx.r31.u32 + 4, ctx.r26.u16);
      REX_STORE_U16(ctx.r31.u32 + 6, ctx.r26.u16);
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.cr6.compare<uint32_t>(ctx.r15.u32, 0, ctx.xer);
        ctx.r4.u64 = ctx.cr6.eq ? ctx.r21.u64 : ctx.r15.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(StringInsert_82BA8850, 0x82BBE574);
      }
      ctx.r3.u64 = ctx.r31.u64;
    } else {
      ctx.r3.u64 = ctx.r26.u64;
    }
    REX_STORE_U32(ctx.r30.u32 + 12, ctx.r3.u32);
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r1.u64 + 4288;
    Call(ProcessAndComputeLengthAndProcess_82BA89B0, 0x82BBE590);
    ctx.r3.u64 = ctx.r23.u64;
    Call(HashCstring_82188CF0, 0x82BBE598);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
      ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (ctx.cr6.eq) ctx.r4.u64 = ctx.r21.u64;
      ctx.r5.u64 = ctx.r1.u64 + 192;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r16.u32 + 4);
      Call(sub_82BBCD00, 0x82BBE5C4);
    }
  }

  void LoadWidgetAssetTransitions() const {
    ReadWidgetAssetWord(156, ctx.r11, ctx.r10, 0x82BBE654);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 156);
    ctx.r19.u64 = ctx.r26.u64;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r7.s64 = -2113273856;
    ctx.r8.s64 = -2113208320;
    ctx.r9.s64 = -2113208320;
    ctx.r10.s64 = kWidgetScriptMessages;
    ctx.r11.s64 = kWidgetScriptMessages;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r7.u32 - 16596));
    ctx.r21.u64 = ctx.r16.u64 + 56;
    ctx.r23.s64 = ctx.r8.s64 - 6332;
    ctx.r22.s64 = ctx.r9.s64 - 6344;
    ctx.r20.s64 = kWidgetScriptMessages - 6788;
    ctx.r18.s64 = kWidgetScriptMessages - 6812;
    do {
      AllocateWidgetAssetRecord(148, ctx.r18.u64, 197, 0x82BBE694, 0x82BBE6A8);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        InitializeWidgetAssetArray(ctx.r30, ctx.r31.u64 + 4, 0x82BBE6DC, 0x82BBE6EC);
        InitializeWidgetAssetArray(ctx.r30, ctx.r31.u64 + 52, 0x82BBE714, 0x82BBE724);
        InitializeWidgetAssetArray(ctx.r30, ctx.r31.u64 + 100, 0x82BBE74C, 0x82BBE75C);
      } else {
        ctx.r31.u64 = ctx.r26.u64;
      }
      ReadWidgetAssetWord(92, ctx.r11, ctx.r10, 0x82BBE780);
      DecodeWidgetAssetBytes(92, 192, ctx.r9, 0x82BBE79C);
      HashWidgetAssetName(ctx.r31.u32, 0x82BBE7A4);
      ReadWidgetAssetWord(152, ctx.r8, ctx.r7, 0x82BBE7C4);
      ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 152);
      ctx.r30.u64 = ctx.r26.u64;
      ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r29.u64 = ctx.r31.u64 + 4;
        LoadWidgetAssetCommands(ctx.r30, ctx.r29.u64, 152, 0x82BBE7F4);
      }
      LoadWidgetAssetTransitionEdges();
      ReadWidgetAssetWord(148, ctx.r11, ctx.r10, 0x82BBEAF4);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 148);
      ctx.r30.u64 = ctx.r26.u64;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r29.u64 = ctx.r31.u64 + 52;
        LoadWidgetAssetCommands(ctx.r30, ctx.r29.u64, 148, 0x82BBEB24);
      }
      ReserveWidgetAssetArray(ctx.r21.u64, 176, 104, 0x82BBEBF0);
      ++ctx.r19.u64;
      const auto record = fable2_ui_append_widget_table(base, ctx.r21.u32, ctx.r31.u32);
      ctx.r10.u64 = record.storage;
      ctx.r9.u64 = record.offset;
      ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 156);
      ctx.r11.u64 = record.inserted_count;
      ctx.r7.u64 = ctx.r11.u64 + 1;
      ctx.cr6.compare<int32_t>(ctx.r19.s32, ctx.r8.s32, ctx.xer);
    } while (ctx.cr6.lt);
    ctx.r20.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
    ctx.r18.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
  }

  void LoadWidgetAssetTransitionEdges() const {
    ReadWidgetAssetWord(136, ctx.r11, ctx.r10, 0x82BBE894);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
    ctx.r24.u64 = ctx.r26.u64;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r27.u64 = ctx.r31.u64 + 100;
    do {
      AllocateWidgetAssetRecord(56, ctx.r20.u64, 222, 0x82BBE8AC, 0x82BBE8C0);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        InitializeWidgetAssetArray(ctx.r29, ctx.r30.u64 + 8, 0x82BBE8F4, 0x82BBE904);
      } else {
        ctx.r30.u64 = ctx.r26.u64;
      }
      ReadWidgetAssetWord(92, ctx.r11, ctx.r10, 0x82BBE928);
      DecodeWidgetAssetBytes(92, 192, ctx.r9, 0x82BBE944);
      HashWidgetAssetName(ctx.r30.u32, 0x82BBE94C);
      ReadWidgetAssetWord(92, ctx.r8, ctx.r7, 0x82BBE96C);
      DecodeWidgetAssetBytes(92, 192, ctx.r11, 0x82BBE988);
      HashWidgetAssetName(ctx.r30.u32 + 4, 0x82BBE990);
      ReadWidgetAssetWord(140, ctx.r10, ctx.r9, 0x82BBE9B0);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 140);
      ctx.r29.u64 = ctx.r26.u64;
      ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r28.u64 = ctx.r30.u64 + 8;
        LoadWidgetAssetCommands(ctx.r29, ctx.r28.u64, 140, 0x82BBE9E0);
      }
      ReserveWidgetAssetArray(ctx.r27.u64, 168, 104, 0x82BBEAAC);
      ++ctx.r24.u64;
      const auto record = fable2_ui_append_widget_table(base, ctx.r27.u32, ctx.r30.u32);
      ctx.r10.u64 = record.storage;
      ctx.r9.u64 = record.offset;
      ctx.r11.u64 = record.inserted_count;
      ctx.r8.u64 = ctx.r11.u64 + 1;
      ctx.r7.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
      ctx.cr6.compare<int32_t>(ctx.r24.s32, ctx.r7.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void LoadWidgetAssetCommands(PPCRegister& index, uint64_t list, uint32_t count_offset,
                               uint32_t resume) const {
    do {
      ReadWidgetAssetWord(92, ctx.r11, ctx.r10, resume);
      DecodeWidgetAssetBytes(92, 192, ctx.r9, resume + 0x1c);
      ReadWidgetAssetWord(96, ctx.r8, ctx.r7, resume + 0x38);
      DecodeWidgetAssetBytes(96, 4288, ctx.r11, resume + 0x54);
      ctx.r5.u64 = ctx.r1.u64 + 4288;
      ctx.r4.u64 = ctx.r1.u64 + 192;
      ctx.r3.u64 = ctx.r16.u64;
      Call(sub_82BBF048, resume + 0x64);
      REX_STORE_U32(ctx.r1.u32 + 104, ctx.r3.u32);
      ctx.r4.u64 = ctx.r1.u64 + 104;
      ctx.r3.u64 = list;
      Call(ProcessAndComputeAndProcess29_82BBA130, resume + 0x74);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + count_offset);
      ++index.u64;
      ctx.cr6.compare<int32_t>(index.s32, ctx.r10.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ReadWidgetAssetWord(uint32_t offset, PPCRegister& table, PPCRegister& method, uint32_t resume) const {
    table.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r1.u64 + offset;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    method.u64 = REX_LOAD_U32(table.u32 + 4);
    VirtualCall(method.u32, resume);
  }

  void DecodeWidgetAssetBytes(uint32_t size, uint32_t buffer, PPCRegister& method, uint32_t resume) const {
    ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + size);
    ctx.r4.u64 = 1;
    method.u64 = REX_LOAD_U32(ctx.r25.u32 + 19056);
    ctx.r3.u64 = ctx.r1.u64 + buffer;
    VirtualCall(method.u32, resume);
  }

  void HashWidgetAssetName(uint32_t output, uint32_t resume) const {
    ctx.r3.u64 = ctx.r1.u64 + 192;
    Call(HashCstring_82188CF0, resume);
    REX_STORE_U32(output, ctx.r3.u32);
  }

  void AllocateWidgetAssetRecord(uint32_t bytes, uint64_t label, uint32_t line,
                                 uint32_t lookup, uint32_t allocate) const {
    Call(GetSingleton_82BA8718, lookup);
    ctx.r4.u64 = bytes;
    ctx.r5.u64 = label;
    ctx.r6.u64 = ctx.r17.u64;
    ctx.r7.u64 = line;
    Call(ProcessIndexedRegion2_82BA8F18, allocate);
  }

  void InitializeWidgetAssetArray(PPCRegister& result, uint64_t collection,
                                  uint32_t serialize, uint32_t clear) const {
    ctx.fpscr.disableFlushMode();
    fable2_ui_initialize_widget_asset_array(base, static_cast<uint32_t>(collection), ctx.f31.f64);
    result.u64 = collection;
    ctx.r6.u64 = ctx.r22.u64;
    ctx.r3.u64 = result.u64;
    ctx.r5.u64 = ctx.r23.u64;
    ctx.r4.u64 = 32;
    Call(Serialize_82CA3EB8, serialize);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = result.u64;
    Call(ProcessAndClearIndexedRegion_82BBF648, clear);
  }

  void ReserveWidgetAssetArray(uint64_t collection, uint32_t original_count,
                               uint32_t computed_count, uint32_t resume) const {
    const auto state = fable2_ui_indexed_buffer_state(base, static_cast<uint32_t>(collection));
    ctx.r11.u64 = state.capacity;
    ctx.r10.u64 = state.count;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r11.s64 = ctx.r11.s32;
    ctx.fpscr.disableFlushMode();
    const auto growth = fable2_ui_indexed_growth(base, static_cast<uint32_t>(collection), ctx.r11.s32);
    ctx.f0.f64 = growth.scale;
    ctx.r5.u64 = 0;
    REX_STORE_U64(ctx.r1.u32 + original_count, ctx.r11.u64);
    ctx.f13.u64 = ctx.r11.u64;
    ctx.f12.f64 = static_cast<double>(ctx.f13.s64);
    ctx.r3.u64 = collection;
    ctx.f11.f64 = growth.capacity_float;
    ctx.f10.f64 = growth.scaled_capacity;
    ctx.f9.s64 = growth.truncated_capacity;
    REX_STORE_U64(ctx.r1.u32 + computed_count, ctx.f9.u64);
    ctx.r11.u64 = ctx.f9.u32;
    ctx.r4.u64 = growth.reservation;
    Call(ProcessAndClearIndexedRegion_82BBF648, resume);
  }

  void CloseWidgetAssetStream() const {
    ctx.r3.u64 = ctx.r16.u64;
    Call(ProcessAndProcessAndProcess1612_822D0488, 0x82BBEC2C);
    ctx.cr6.compare<uint32_t>(ctx.r14.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ReleaseWidgetAssetString(ctx.r14.u64, 166, 0x82BBEC40, 0x82BBEC4C);
    ctx.r11.s64 = kWidgetScriptMessages;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r10.s64 = kWidgetScriptMessages - 7716;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r10.u32);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kWidgetAssetCallbacks;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 19052);
      VirtualCall(ctx.r10.u32, 0x82BBEC74);
      REX_STORE_U32(ctx.r1.u32 + 84, ctx.r26.u32);
    }
    ctx.r11.s64 = kWidgetScriptMessages;
    ctx.cr6.compare<uint32_t>(ctx.r15.u32, 0, ctx.xer);
    ctx.r10.s64 = kWidgetScriptMessages - 7728;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r10.u32);
    if (!ctx.cr6.eq) ReleaseWidgetAssetString(ctx.r15.u64, 126, 0x82BBEC98, 0x82BBECA4);
    ctx.cr6.compare<uint32_t>(ctx.r20.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ReleaseWidgetAssetString(ctx.r20.u64, 134, 0x82BBECB8, 0x82BBECC4);
    ctx.cr6.compare<uint32_t>(ctx.r18.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ReleaseWidgetAssetString(ctx.r18.u64, 118, 0x82BBECD8, 0x82BBECE4);
  }

  void ReleaseWidgetAssetString(uint64_t storage, uint32_t capacity, uint32_t lookup,
                                uint32_t release) const {
    ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + capacity);
    ctx.r31.u64 = ctx.r11.u64 + 1;
    Call(GetSingleton_82BA8718, lookup);
    ctx.r4.u64 = storage;
    ctx.r5.u64 = ctx.r31.u64;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void ConstructTransitionCommand() const {
    Enter(__savegprlr_20, 0x82BBF050, 192);
    ctx.r30.s64 = kWidgetTransitionCachePage;
    ctx.r21.u64 = ctx.r4.u64;
    ctx.r20.u64 = ctx.r5.u64;
    const std::array cache_registers{
        &ctx.r25, &ctx.r22, &ctx.r23, &ctx.r24, &ctx.r26, &ctx.r27, &ctx.r28, &ctx.r29,
    };
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 13076);
    for (uint32_t index = 0; index < cache_registers.size(); ++index) {
      cache_registers[index]->s64 = kWidgetTransitionCachePage;
      const auto name = fable2_ui_widget_transition_name(index);
      ctx.r11.u64 = ctx.r31.u32 & name.bit;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) continue;
      const uint32_t flags = ctx.r31.u32 | name.bit;
      if (index == 7) {
        ctx.r10.s64 = name.page;
        ctx.r11.u64 = flags;
      } else {
        ctx.r11.s64 = name.page;
        ctx.r31.u64 = flags;
      }
      ctx.r3.s64 = name.page + name.offset;
      fable2_ui_mark_transition_cached(base, flags);
      Call(HashCstring_82188CF0, 0x82BBF088 + index * 0x28);
      fable2_ui_store_transition_hash(base, index, ctx.r3.u32);
    }

    ctx.r11.s64 = kWidgetScriptMessages;
    ctx.r10.s64 = kWidgetScriptMessages;
    ctx.r31.s64 = kWidgetScriptMessages - 6952;
    ctx.r30.s64 = kWidgetScriptMessages - 6708;
    Call(GetSingleton_82BA8718, 0x82BBF1B8);
    ctx.r4.u64 = 8;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r7.u64 = 456;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BBF1CC);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r20.u64;
    Call(HashCstring_82188CF0, 0x82BBF1D8);
    REX_STORE_U32(ctx.r31.u32 + 4, ctx.r3.u32);
    ctx.r3.u64 = ctx.r21.u64;
    Call(HashCstring_82188CF0, 0x82BBF1E4);
    const auto match = fable2_ui_store_widget_transition_kind(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r11.u64 = match.match_or_last;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
    if (match.matched) ctx.r11.u64 = match.kind;
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_20, 192);
  }

  void ApplyTransition() const {
    Enter(__savegprlr_28, 0x82BBECF8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.s64 = -1;
    ctx.r11.u64 = 0;
    const auto match = fable2_ui_find_widget_record(base, ctx.r31.u32, ctx.r4.u32, true);
    ctx.r9.u64 = match.count;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r8.u64 = match.record;
      ctx.r7.u64 = match.record_key;
      if (match.found) ctx.r28.u64 = match.index;
    }

    auto group = fable2_ui_widget_transition_group(base, ctx.r31.u32, 0, false);
    ctx.r11.u64 = group.index;
    ctx.r10.u64 = group.table;
    ctx.r9.u64 = group.offset;
    ctx.r8.u64 = group.entry;
    RunTransitionCommands(group.entry, 92, 84, 0x82BBED80);

    group = fable2_ui_widget_transition_group(base, ctx.r31.u32, ctx.r28.u32, true);
    ctx.r11.u64 = group.table;
    ctx.r10.u64 = group.offset;
    ctx.r9.u64 = group.entry;
    RunTransitionCommands(group.entry, 44, 36, 0x82BBEDCC);
    Leave(__restgprlr_28, 128);
  }

  void RunTransitionCommands(uint32_t entry, uint32_t count_offset, uint32_t commands_offset,
                             uint32_t resume) const {
    ctx.r30.u64 = REX_LOAD_U32(entry + count_offset);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r29.u64 = 0;
    do {
      const auto group = fable2_ui_widget_transition_group(base, ctx.r31.u32, 0, false);
      ctx.r11.u64 = group.index;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r10.u64 = group.table;
      ctx.r9.u64 = group.offset;
      ctx.r8.u64 = group.entry;
      ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + commands_offset);
      ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r29.u32);
      Call(sub_82BBEDE0, resume);
      ctx.xer.ca = ctx.r30.u32 > 0;
      --ctx.r30.u64;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      ctx.r29.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void ApplyCommand() const {
    EnterInline(96, false);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    const auto match = fable2_ui_find_widget_record(base, ctx.r3.u32, ctx.r8.u32, false);
    ctx.r9.u64 = match.count;
    ctx.r31.u64 = 0;
    ctx.r11.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r7.u64 = match.table;
      ctx.r10.u64 = match.cursor;
      ctx.r6.u64 = match.record;
      ctx.r5.u64 = match.record_key;
      if (match.found) ctx.r31.u64 = match.record;
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 7, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = kWidgetCommandJumpTable;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + 4 * ctx.r11.u32);
      ctx.ctr.u64 = ctx.r0.u64;
      ExecuteCommand(ctx.r11.u32);
    }
    LeaveInline(96, false);
  }

  void ExecuteCommand(uint32_t command) const {
    switch (command) {
      case 0:
        if (LoadActiveRecordWidget(ctx.r11)) return;
        OpenRecordWidget(0x82BBEEB8);
        ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r4.u64 = 1;
        ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 92);
        VirtualCall(ctx.r8.u32, 0x82BBF034);
        break;
      case 1:
        if (!LoadActiveRecordWidget(ctx.r11)) OpenRecordWidget(0x82BBEF08);
        ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
        VirtualCall(ctx.r10.u32, 0x82BBEF20);
        ctx.r9.u64 = ctx.r3.u8;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
        if (ctx.cr6.eq) return;
        ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
        ctx.r4.u64 = 0;
        VirtualCall(ctx.r10.u32, 0x82BBF034);
        break;
      case 2:
      case 6:
      case 7:
        if (!LoadActiveRecordWidget(ctx.r3)) return;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r4.u64 = command != 7;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + (command == 2 ? 92 : 100));
        VirtualCall(ctx.r10.u32, 0x82BBF034);
        break;
      case 3:
        if (!LoadActiveRecordWidget(ctx.r4)) return;
        ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
        VirtualCall(ctx.r10.u32, 0x82BBEF78);
        ctx.r9.u64 = 0;
        REX_STORE_U32(ctx.r31.u32 + 8, 0);
        break;
      case 4:
      case 5:
        if (!LoadActiveRecordWidget(ctx.r11)) return;
        const auto flags = fable2_ui_widget_visibility(base, ctx.r11.u32, command == 4);
        ctx.r9.u64 = flags.previous;
        ctx.r10.u64 = flags.target_flags;
        ctx.r8.u64 = flags.current | (command == 5 ? uint64_t{flags.previous} << 32 : 0);
        break;
    }
  }

  bool LoadActiveRecordWidget(PPCRegister& reg) const {
    reg.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(reg.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void OpenRecordWidget(uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r4.s64 = kUiStrings + 3224;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
    VirtualCall(ctx.r10.u32, resume);
    REX_STORE_U32(ctx.r31.u32 + 8, ctx.r3.u32);
  }

  void DispatchByName() const {
    Enter(__savegprlr_28, 0x82BBF2F0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r30.u64 = 0;
    Call(HashCstring_82188CF0, 0x82BBF308);
    const auto match = fable2_ui_find_widget_record(base, ctx.r31.u32, ctx.r3.u32, false);
    ctx.r9.u64 = match.count;
    ctx.r11.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r8.u64 = match.table;
      ctx.r10.u64 = match.cursor;
      ctx.r7.u64 = match.record;
      ctx.r6.u64 = match.record_key;
      if (match.found) {
        ctx.r11.u64 = match.index << 2;
        ctx.r30.u64 = match.record;
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) DispatchRecordCallback();
      } else {
        ctx.cr6.compare<int32_t>(match.index, ctx.r9.s32, ctx.xer);
      }
    }
    ctx.r11.u64 = std::countl_zero(ctx.r30.u32);
    ctx.r10.u64 = ctx.r30.u32 == 0;
    ctx.r3.u64 = ctx.r10.u64 ^ 1;
    Leave(__restgprlr_28, 128);
  }

  void DispatchRecordCallback() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;

    ctx.r3.u64 = ctx.r11.u32;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
    VirtualCall(ctx.r10.u32, 0x82BBF384);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
    VirtualCall(ctx.r8.u32, 0x82BBF39C);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(HashCstring_82188CF0, 0x82BBF3B0);
    ctx.r4.u64 = ctx.r3.u32 & 0x7fffffff;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.u64 = 0;
    ctx.r7.u64 = 0;
    ctx.r8.u64 = 0;
    ctx.r9.u64 = 0;
    VirtualCall(ctx.r11.u32, 0x82BBF3D8);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)       \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                 \
      __imp__##symbol(ctx, base);                       \
      return;                                         \
    }                                                 \
    WidgetDataCall{{ctx, base}}.operation(__VA_ARGS__); \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiWidgetData.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
