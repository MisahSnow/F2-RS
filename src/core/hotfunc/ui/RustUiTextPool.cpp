#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextPool.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(CriticalSection_EnterOrTry_82200688);
DECLARE_REX_FUNC(ProcessAndLeaveCritical_821C3628);
DECLARE_REX_FUNC(FindTreeLeaf_825CB448);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1941_82C08618);

namespace {

constexpr int64_t kState = -2093809664;
constexpr int64_t kStorageTypes = -2113863680;

struct FreeLink { int64_t offset; uint32_t storage, width; uint8_t guard; };
struct TakeSlot { int64_t offset; uint32_t storage, width, successor; uint8_t guard; };
struct ReturnedSlot { uint64_t delta; int64_t offset; uint32_t storage, head, index; };
struct PoolConfiguration { int64_t pool; uint32_t width, capacity, reserve; };
struct PoolMembership { uint32_t pool, length; bool above_start, contains; };
struct Quota {
  uint64_t remainder;
  uint32_t reserve, capacity, keys, used, limit, available;
  bool check_reserve, allowed;
};
struct QuotaRange { uint32_t first, sentinel; };

extern "C" {
uint32_t fable2_ui_text_pool_initialize(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t);
void fable2_ui_text_pool_attach(uint8_t*, uint32_t, uint32_t);
FreeLink fable2_ui_text_pool_link_slot(uint8_t*, uint32_t, uint32_t, bool);
TakeSlot fable2_ui_text_pool_take_slot(uint8_t*, uint32_t, uint32_t, uint32_t);
ReturnedSlot fable2_ui_text_pool_return_slot(uint8_t*, uint32_t, uint64_t);
uint32_t fable2_ui_text_pool_publish_head(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_pool_finish_return(uint8_t*, uint32_t);
uint8_t fable2_ui_text_pool_guard(uint8_t*, uint32_t);
uint32_t fable2_ui_text_pool_status(uint8_t*, uint32_t, bool);
int64_t fable2_ui_text_pool_global(bool);
uint8_t fable2_ui_text_pool_ready(uint8_t*, uint32_t);
int64_t fable2_ui_text_pool_prepare_managed(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
bool fable2_ui_text_pool_publish_managed(uint8_t*, uint32_t, uint32_t);
PoolConfiguration fable2_ui_text_pool_configuration(uint8_t*, uint32_t, bool);
PoolMembership fable2_ui_text_pool_membership(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_pool_change_available(uint8_t*, uint32_t, bool);
Quota fable2_ui_text_pool_quota(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_pool_set_quota(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_pool_release_quota(uint8_t*, uint32_t);
QuotaRange fable2_ui_text_pool_quota_range(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_pool_clear_quotas(uint8_t*, uint32_t);
}

struct TextPoolCall : fable2::ui::GuestFrame {
  void GuardSlot(uint64_t address, uint32_t mode, uint32_t resume) const {
    ctx.r3.u64 = address;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r5.u64 = mode;
    Call(sub_82CBB610, resume);
  }

  void InitializeSlots(bool secondary) const {
    const uint32_t entry = secondary ? 0x82C091B0 : 0x82C08648;
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = ctx.r4.u64;
    ctx.r10.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r9.u64 = fable2_ui_text_pool_initialize(base, ctx.r31.u32, ctx.r11.u32,
                                              ctx.r10.u32, ctx.r30.u8, ctx.r7.u8);
    ctx.r8.u64 = 0;
    ctx.r6.s64 = kStorageTypes - (secondary ? 22032 : 22224);
    ctx.r5.u64 = 65536;
    ctx.r4.u64 = ctx.r10.u64;
    ctx.r3.u64 = ctx.r11.u64;
    Call(secondary ? sub_82B4DDD8 : sub_82B4DDC0, entry + 0x60);
    ctx.r5.u64 = ctx.r30.u8;
    fable2_ui_text_pool_attach(base, ctx.r31.u32, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
      Call(sub_82B37FF0, entry + 0x78);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r11.u64 = 0;
    ctx.xer.ca = ctx.r10.u32 > 0;
    ctx.r9.u64 = ctx.r10.u64 - 1;
    ctx.cr0.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      do {
        ctx.r30.u64 = ctx.r11.u64 + 1;
        const auto slot = fable2_ui_text_pool_link_slot(base, ctx.r31.u32, ctx.r11.u32, false);
        ctx.r9.u64 = slot.width;
        ctx.r10.u64 = slot.storage;
        ctx.r11.s64 = slot.offset;
        ctx.r8.u64 = slot.guard;
        ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
        ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) GuardSlot(ctx.r3.u64, 2, entry + 0xC8);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r11.u64 = ctx.r30.u64;
        --ctx.r10.u64;
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r7.u64 = uint64_t{REX_LOAD_U32(ctx.r31.u32 + 8)} - 1;
    const auto end = fable2_ui_text_pool_link_slot(base, ctx.r31.u32, ctx.r7.u32, true);
    ctx.r9.s64 = -1;
    ctx.r8.u64 = end.width;
    ctx.r11.u64 = end.storage;
    ctx.r10.s64 = end.offset;
    ctx.r6.u64 = end.guard;
    ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) GuardSlot(ctx.r3.u64, 2, entry + 0x114);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void TakeSlot() const {
    EnterInline(96, false);
    ctx.r10.u64 = fable2_ui_text_pool_status(base, ctx.r3.u32, false);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_text_pool_status(base, ctx.r3.u32, true);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      ctx.r9.u64 = ctx.r10.u64 - 1;
      const auto slot = fable2_ui_text_pool_take_slot(base, ctx.r3.u32, ctx.r11.u32, ctx.r10.u32);
      ctx.r4.u64 = slot.width;
      ctx.r10.u64 = slot.storage;
      ctx.r11.s64 = slot.offset;
      ctx.r8.u64 = slot.guard;
      ctx.r7.u64 = slot.successor;
      ctx.r31.u64 = ctx.r11.u64 + ctx.r10.u64;
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = 4;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82CBB610, 0x82C087F4);
      }
      ctx.r3.u64 = ctx.r31.u64;
    } else {
      ctx.r3.u64 = 0;
    }
    LeaveInline(96, false);
  }

  void ReturnSlot() const {
    Enter(__savegprlr_29, 0x82C08818, 112);
    ctx.r31.u64 = ctx.r3.u64;
    const auto slot = fable2_ui_text_pool_return_slot(base, ctx.r31.u32, ctx.r4.u64);
    ctx.r11.u64 = slot.storage;
    ctx.r9.u64 = slot.delta;
    ctx.r8.u64 = slot.head;
    ctx.r30.u64 = slot.index;
    ctx.r10.s64 = slot.offset;
    ctx.r29.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.r4.u64 = ctx.r29.u64;
    Call(ProcessAndProcessAndProcess1941_82C08618, 0x82C08848);
    ctx.r7.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = fable2_ui_text_pool_publish_head(base, ctx.r31.u32, ctx.r30.u32);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = fable2_ui_text_pool_guard(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) GuardSlot(ctx.r29.u64, 2, 0x82C08888);
    ctx.r11.u64 = fable2_ui_text_pool_finish_return(base, ctx.r31.u32);
    Leave(__restgprlr_29, 112);
  }

  void InitializeManagedPool() const {
    Enter(__savegprlr_28, 0x82C088A8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r11.u64 = fable2_ui_text_pool_ready(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_28, 128);
      return;
    }
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C088D8);
    const int64_t bytes = fable2_ui_text_pool_prepare_managed(base, ctx.r31.u32, ctx.r29.u32,
                                                          ctx.r30.u32, ctx.r28.u32);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r3.u64 = 28;
    ctx.r30.s64 = bytes;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C088F4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = 0;
      ctx.r7.u64 = fable2_ui_text_pool_ready(base, ctx.r28.u32);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r30.u64;
      Call(sub_82C08648, 0x82C08910);
    } else {
      ctx.r3.u64 = 0;
    }
    const bool published = fable2_ui_text_pool_publish_managed(base, ctx.r31.u32, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (published) ctx.r11.u64 = 1;
    ctx.r3.u64 = published;
    Leave(__restgprlr_28, 128);
  }

  void ConfigurePool(bool secondary, uint32_t resume) const {
    const auto configuration = fable2_ui_text_pool_configuration(base, ctx.r31.u32, secondary);
    ctx.r11.s64 = kState;
    ctx.r3.s64 = configuration.pool;
    ctx.r6.u64 = configuration.reserve;
    ctx.r5.u64 = configuration.capacity;
    ctx.r4.u64 = configuration.width;
    Call(sub_82C088A0, resume);
  }

  void InitializePoolPair() const {
    EnterInline(96, false);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C0894C);
    ctx.r31.u64 = ctx.r3.u64;
    ConfigurePool(false, 0x82C08968);
    ctx.r10.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ConfigurePool(true, 0x82C089A4);
      ctx.r10.u64 = ctx.r3.u8;
      ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
      ctx.r8.u64 = ctx.r9.u32 >> 5;
      ctx.r3.u64 = ctx.r8.u64 ^ 1;
    } else {
      ctx.r3.u64 = 0;
    }
    LeaveInline(96, false);
  }

  void EnterLock(uint32_t slot, uint32_t resume) const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r31.u64 + 28;
    ctx.r3.u64 = ctx.r1.u64 + slot;
    Call(CriticalSection_EnterOrTry_82200688, resume);
  }

  void LeaveLock(uint32_t slot, uint32_t resume) const {
    ctx.r3.u64 = ctx.r1.u64 + slot;
    Call(ProcessAndLeaveCritical_821C3628, resume);
  }

  void Release() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r1.u32 + 156, ctx.r4.u32);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r11.u64 = fable2_ui_text_pool_ready(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      EnterLock(88, 0x82C08A04);
      const auto membership = fable2_ui_text_pool_membership(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r3.u64 = membership.pool;
      if (membership.above_start) ctx.r10.u64 = membership.length;
      ctx.r11.u64 = membership.contains;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r30.u64;
        Call(ProcessAndProcessAndProcess1942_82C08810, 0x82C08A40);
        ctx.r11.u64 = fable2_ui_text_pool_change_available(base, ctx.r31.u32, true);
        ctx.r30.u64 = ctx.r31.u64 + 16;
        ctx.r5.u64 = ctx.r1.u64 + 156;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(FindTreeLeaf_825CB448, 0x82C08A60);
        ReleaseKey();
      }
      LeaveLock(88, 0x82C08AE4);
    }
    LeaveInline(128, true);
  }

  void ReleaseKey() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r30.u32, ctx.xer);
    if (ctx.r10.u32 == 0 || ctx.r10.u32 != ctx.r30.u32) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r9.u64 = fable2_ui_text_pool_release_quota(base, ctx.r11.u32);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndSpliceAndProcess4_8246FFC8, 0x82C08ADC);
    }
  }

  void ClearQuotaTree() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64 + 28;
    Call(NoOp_Stub_829CE870, 0x82C08B3C);
    const auto tree = fable2_ui_text_pool_quota_range(base, ctx.r31.u32, ctx.r1.u32);
    ctx.r11.u64 = tree.sentinel;
    ctx.r4.u64 = ctx.r31.u64 + 16;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r10.u64 = tree.first;
    REX_STORE_U32(ctx.r1.u32 + 84, tree.sentinel);
    ctx.r6.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
    REX_STORE_U32(ctx.r1.u32 + 92, tree.first);
    ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 88);
    Call(ValidateAndProcessNode_823FB338, 0x82C08B68);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    Call(Free_Thunk_824FE010, 0x82C08B70);
    ctx.r11.u64 = 0;
    fable2_ui_text_pool_clear_quotas(base, ctx.r31.u32);
    LeaveInline(112, false);
  }

  void LookupQuota(uint32_t resume) const {
    ctx.r4.u64 = ctx.r1.u64 + 156;
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessAndProcessAndProcess1049_82365FF0, resume);
  }

  bool ResolveQuota() const {
    const auto quota = fable2_ui_text_pool_quota(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r11.u64 = quota.reserve;
    ctx.r10.u64 = quota.capacity;
    ctx.r9.u64 = quota.keys;
    ctx.r8.u64 = quota.remainder;
    ctx.r30.u64 = quota.used;
    ctx.r7.u64 = quota.limit;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r7.u32, ctx.xer);
    if (ctx.cr6.lt) ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (quota.check_reserve) {
      ctx.r10.u64 = quota.available;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    }
    return quota.allowed;
  }

  void Allocate() const {
    Enter(__savegprlr_28, 0x82C08B98, 128);
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r1.u32 + 156, ctx.r4.u32);
    ctx.r11.u64 = fable2_ui_text_pool_ready(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      EnterLock(80, 0x82C08BC0);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r28.u64 = ctx.r31.u64 + 16;
        LookupQuota(0x82C08BF0);
        if (ResolveQuota()) {
          ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
          Call(ProcessAndProcessAndProcess1917_82C08778, 0x82C08C2C);
          ctx.r29.u64 = ctx.r3.u64;
          ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r11.u64 = fable2_ui_text_pool_change_available(base, ctx.r31.u32, false);
            LookupQuota(0x82C08C50);
            ctx.r10.u64 = ctx.r3.u64;
            ctx.r9.u64 = fable2_ui_text_pool_set_quota(base, ctx.r10.u32, ctx.r30.u32);
            LeaveLock(80, 0x82C08C64);
            ctx.r3.u64 = ctx.r29.u64;
            Leave(__restgprlr_28, 128);
            return;
          }
        }
      }
      LeaveLock(80, 0x82C08BD4);
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_28, 128);
  }

  void SelectPool(PPCFunc* operation) const {
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r11.s64 = kState;
    ctx.r3.s64 = fable2_ui_text_pool_global(!ctx.cr6.eq);
    operation(ctx, base);
  }

  void ReleaseFromPool() const { SelectPool(ProcessAndProcessAndProcess2287_82C089C8); }
  void AllocateFromPool() const { SelectPool(ProcessAndProcessAndProcess1277_82C08B90); }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)      \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    TextPoolCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextPool.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
