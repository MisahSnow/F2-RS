#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <bit>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiOwnedCollection.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(Serialize_82CA3EB8);
DECLARE_REX_FUNC(ProcessAndClearIndexedRegion_82BBF648);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess65_82BC0CC0);
DECLARE_REX_FUNC(ProcessAndGrowAndSerialize_823F99E8);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess34_82BC3018);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess47_82BAA458);
DECLARE_REX_FUNC(ProcessAndIndexedRegion2_823F9A78);

namespace {
constexpr int64_t kOwnerVtables = -2112880640;
constexpr int64_t kGrowthScale = -2113273856;

extern "C" {
uint64_t fable2_ui_handle_collection(uint64_t, uint32_t);
void fable2_ui_init_handle_collection_owner(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_init_handle_collection_header(uint8_t*, uint64_t);
void fable2_ui_set_handle_collection_child(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_init_serialized_collection(uint8_t*, uint32_t, uint32_t);
}

struct OwnedCollection : fable2::ui::GuestFrame {
  void RestoreCollectionScale(uint32_t stack_bytes) const {
    ctx.r1.u64 += stack_bytes;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 56);
    __restgprlr_27(ctx, base);
  }

  void SerializeAndReserve(uint32_t serialize, uint32_t reserve, PPCRegister& descriptor) const {
    ctx.r4.u64 = 32;
    ctx.r3.u64 = descriptor.u64;
    Call(Serialize_82CA3EB8, serialize);
    ctx.r5.u64 = ctx.r4.u64 = 0;
    ctx.r3.u64 = descriptor.u64;
    Call(ProcessAndClearIndexedRegion_82BBF648, reserve);
  }

  void InitializeRecordCollections() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_27, 0x82BC44F8);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 56, ctx.f31.u64);
    Frame(144);
    ctx.r11.s64 = kGrowthScale;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r10.s64 = ctx.r9.s64 = -2113208320;
    const uint32_t scale = REX_LOAD_U32(ctx.r11.u32 - 16596);
    ctx.f31.f64 = std::bit_cast<float>(scale);
    ctx.r28.s64 = ctx.r10.s64 - 6344;
    ctx.r27.s64 = ctx.r9.s64 - 6332;
    for (uint32_t section = 0; section < 4; ++section) {
      ctx.r29.u64 = ctx.r31.u64 + 12 + 48 * section;
      const uint32_t stored_scale = section == 0 ? scale : std::bit_cast<uint32_t>(static_cast<float>(ctx.f31.f64));
      fable2_ui_init_serialized_collection(base, ctx.r29.u32, stored_scale);
      ctx.r6.u64 = ctx.r28.u64;
      ctx.r5.u64 = ctx.r27.u64;
      SerializeAndReserve(0x82BC4548 + 56 * section, 0x82BC4558 + 56 * section, ctx.r29);
    }
    ctx.r3.u64 = ctx.r31.u64;
    RestoreCollectionScale(144);
  }

  void InitializeRecordCollection() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kGrowthScale - 16596;
    ctx.r11.u64 = 0;
    ctx.fpscr.disableFlushMode();
    const float argument = static_cast<float>(ctx.f1.f64);
    fable2_ui_init_serialized_collection(base, ctx.r31.u32, std::bit_cast<uint32_t>(argument));
    ctx.f0.f64 = std::bit_cast<float>(REX_LOAD_U32(ctx.r10.u32 - 10860));
    ctx.cr6.compare(ctx.f1.f64, ctx.f0.f64);
    if (ctx.cr6.lt) {
      const uint32_t scale = REX_LOAD_U32(ctx.r10.u32);
      ctx.f0.f64 = std::bit_cast<float>(scale);
      REX_STORE_U32(ctx.r31.u32 + 44, scale);
    }
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r6.s64 = -2113208320 - 6344;
    ctx.r11.s64 = -2113208320;
    ctx.r5.s64 = ctx.r11.s64 - 6332;
    SerializeAndReserve(0x82BC4738, 0x82BC4748, ctx.r31);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  template <bool nested>
  void InitializeOwner() const {
    Enter(__savegprlr_28, nested ? 0x82BC4768 : 0x82BC0E70, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = ctx.r8.s64 = kOwnerVtables;
    ctx.r30.u64 = ctx.r4.u64 = 0;
    ctx.r10.s64 = kOwnerVtables - (nested ? 4792 : 5664);
    ctx.r9.s64 = kGrowthScale;
    ctx.r6.s64 = kOwnerVtables - (nested ? 5172 : 6540);
    ctx.r3.u64 = fable2_ui_handle_collection(ctx.r31.u64, nested ? 16 : 92);
    fable2_ui_init_handle_collection_owner(base, ctx.r31.u32, ctx.r10.u32);
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = std::bit_cast<float>(REX_LOAD_U32(ctx.r9.u32 - 27468));
    if constexpr (nested) {
      Call(ProcessAndProcessAndProcess84_82BC46D0, 0x82BC47AC);
      REX_STORE_U8(ctx.r31.u32 + 64, 0);
      REX_STORE_U32(ctx.r31.u32 + 68, 0);
      REX_STORE_U32(ctx.r31.u32 + 72, 0);
    } else {
      Call(ProcessAndGrowAndSerialize_823F99E8, 0x82BC0EB4);
      ctx.r5.u64 = 76;
      ctx.r4.u64 = 0;
      REX_STORE_U8(ctx.r31.u32 + 140, 0);
      ctx.r3.u64 = ctx.r31.u64 + 16;
      Call(MemSet_SdkRuntime_82CA3190, 0x82BC0EC8);
    }
    ctx.r7.s64 = ctx.r6.s64 = kOwnerVtables;
    ctx.r29.s64 = kOwnerVtables - (nested ? 5152 : 6528);
    ctx.r28.s64 = kOwnerVtables - 6412;
    Call(GetSingleton_82BA8718, nested ? 0x82BC47CC : 0x82BC0EDC);
    ctx.r4.u64 = 28;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r7.u64 = nested ? 49 : 53;
    Call(ProcessIndexedRegion2_82BA8F18, nested ? 0x82BC47E0 : 0x82BC0EF0);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = 0x13370000;
    ctx.r11.u64 = 28;
    ctx.r10.u64 = 0x1337f1d0;
    ctx.xer.ca = ctx.r5.u32 > UINT32_MAX - 16;
    ctx.r3.u64 = fable2_ui_init_handle_collection_header(base, ctx.r5.u64);
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.s64 = kGrowthScale;
      ctx.r4.u64 = 0;
      ctx.r5.s64 = kGrowthScale + 11936;
      Call(ProcessAndVcallAndProcess34_82BC3018, nested ? 0x82BC4810 : 0x82BC0F20);
    }
    ctx.r11.u64 = 1;
    fable2_ui_set_handle_collection_child(base, ctx.r31.u32, ctx.r3.u32, nested ? 65 : 141);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 128);
  }

  void Initialize() const { InitializeOwner<false>(); }
  void InitializeNestedCollection() const { InitializeOwner<true>(); }

  template <bool nested>
  void DestroyOwner() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kOwnerVtables;
    ctx.r10.s64 = kOwnerVtables - (nested ? 4792 : 5664);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r4.u64 = 0;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = nested ? 0x82BC48C0 : 0x82BC0FD0;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      Call(ProcessAndProcessAndProcess47_82BAA458, nested ? 0x82BC48C8 : 0x82BC0FD8);
    }
    ctx.r11.u64 = 0;
    ctx.r4.u64 = 1;
    fable2_ui_set_handle_collection_child(base, ctx.r31.u32, 0, 0);
    ctx.r3.u64 = fable2_ui_handle_collection(ctx.r31.u64, nested ? 16 : 92);
    Call(ProcessAndIndexedRegion2_823F9A78, nested ? 0x82BC48DC : 0x82BC0FEC);
    ctx.r3.u64 = ctx.r31.u64;
    if constexpr (!nested) {
      ctx.r10.s64 = kOwnerVtables;
      ctx.r9.s64 = kOwnerVtables - 5704;
      REX_STORE_U32(ctx.r31.u32, ctx.r9.u32);
    }
    Call(ProcessAndProcessAndProcess65_82BC0CC0, nested ? 0x82BC48E4 : 0x82BC1000);
    LeaveInline(96, false);
  }

  void Destroy() const { DestroyOwner<false>(); }
  void DestroyNestedCollection() const { DestroyOwner<true>(); }

  void Reset() const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = fable2_ui_handle_collection(ctx.r3.u64, 92);
    ProcessAndIndexedRegion2_823F9A78(ctx, base);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation) \
  extern "C" REX_FUNC(symbol) {              \
    if (fable2::functrace::enabled()) {        \
      __imp__##symbol(ctx, base);             \
      return;                                \
    }                                        \
    OwnedCollection{{ctx, base}}.operation(); \
  }
#include "RustUiOwnedCollection.inc"
#undef UI_ENTRY

#endif
