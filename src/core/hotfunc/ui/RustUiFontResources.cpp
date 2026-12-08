#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiFontResources.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(sub_82BFEFA8);
DECLARE_REX_FUNC(sub_82BFECB0);
DECLARE_REX_FUNC(sub_82BFEA10);
DECLARE_REX_FUNC(sub_82C08530);

namespace {

constexpr int64_t kTypeBase = -2113863680;

struct VirtualCall { uint32_t object, table, method; };
struct ResourceOwner { uint32_t handle, owner; };
struct Notification { VirtualCall call; uint32_t mode; };
struct ListContinuation { uint32_t next, observed_owner; };
struct FontString { int64_t pool, address; };
struct Allocation { uint32_t size, slot; int64_t descriptor; };
struct MemberDrop { int64_t descriptor; uint32_t member; };
struct ReleasedType { int64_t interface, descriptor; };
struct RefDrop { int64_t count; VirtualCall call; };

extern "C" {
ResourceOwner fable2_ui_font_unlink(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
VirtualCall fable2_ui_font_member_call(uint8_t*, uint32_t);
void fable2_ui_font_clear_handle(uint8_t*, uint32_t);
uint32_t fable2_ui_font_list_head(uint8_t*, uint32_t);
Notification fable2_ui_font_list_notification(uint8_t*, uint32_t);
ListContinuation fable2_ui_font_list_next(uint8_t*, uint32_t, uint32_t);
int64_t fable2_ui_font_set_string_descriptor(uint8_t*, uint32_t);
FontString fable2_ui_font_select_string(uint8_t);
void fable2_ui_font_clear_options(uint8_t*, uint32_t);
Allocation fable2_ui_font_begin_allocation(uint8_t*, uint32_t, uint8_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
int64_t fable2_ui_font_bind_child(uint8_t*, uint32_t, uint32_t);
MemberDrop fable2_ui_font_begin_drop(uint8_t*, uint32_t, uint8_t);
ReleasedType fable2_ui_font_end_drop(uint8_t*, uint32_t, uint8_t);
RefDrop fable2_ui_font_release_reference(uint8_t*, uint32_t, uint32_t);
VirtualCall fable2_ui_font_interface_call(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_initialize_interface(uint8_t*, uint32_t);
void fable2_ui_font_store_interface(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct FontCall : fable2::ui::GuestFrame {
  void Indirect(VirtualCall call, uint32_t resume) const {
    ctx.r11.u64 = call.table;
    ctx.r10.u64 = call.method;
    ctx.ctr.u64 = call.method;
    if (resume) ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Unlink(uint32_t backlink, bool notify, uint32_t destroy, uint32_t free) const {
    EnterInline(112, true);
    if (notify) ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    const auto link = fable2_ui_font_unlink(base, ctx.r3.u32, backlink);
    ctx.r11.u64 = link.handle;
    ctx.r10.u64 = link.owner;
    ctx.cr6.compare<uint32_t>(link.owner, 0, ctx.xer);
    if (link.owner && notify) {
      ctx.r3.u64 = link.owner;
      Call(sub_82C0D1F8, 0x82BFF640);
    } else if (link.owner) {
      ctx.r11.u64 = link.owner;
    }
    ctx.r31.u64 = fable2_ui_text_record_argument(base, notify ? ctx.r31.u32 : ctx.r3.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.r31.u32) {
      const auto call = fable2_ui_font_member_call(base, ctx.r31.u32);
      ctx.r3.u64 = call.object;
      ctx.cr6.compare<uint32_t>(call.object, 0, ctx.xer);
      if (call.object) Indirect(call, destroy);
      fable2_ui_font_clear_handle(base, ctx.r31.u32);
      ctx.r3.u64 = ctx.r31.u64;
      Call(Free_Thunk_824FE010, free);
    }
    LeaveInline(112, true);
  }

  void NotifyList() const {
    EnterInline(112, true);
    ctx.r31.u64 = fable2_ui_font_list_head(base, ctx.r3.u32);
    ctx.r30.u64 = ctx.r3.u64 + 28;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    while (ctx.r31.u32) {
      const auto notification = fable2_ui_font_list_notification(base, ctx.r31.u32);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<uint32_t>(notification.mode, 0, ctx.xer);
      if (notification.mode) {
        ctx.r5.u64 = 0;
        ctx.r4.u64 = 500;
      }
      Indirect(notification.call, notification.mode ? 0x82C0D244 : 0x82C0D254);
      const auto next = fable2_ui_font_list_next(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r11.u64 = next.observed_owner;
      ctx.r31.u64 = next.next;
      ctx.cr6.compare<uint32_t>(next.next, 0, ctx.xer);
    }
    LeaveInline(112, true);
  }

  void OpenString() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTypeBase;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.r10.s64 = fable2_ui_font_set_string_descriptor(base, ctx.r31.u32);
    Call(AtomicIncrement3_821F7798, 0x82BFF738);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void CloseString() const {
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.s64 = kTypeBase;
    ctx.r3.u64 = ctx.r11.u64 + 4;
    ctx.r9.s64 = fable2_ui_font_set_string_descriptor(base, ctx.r11.u32);
    DestructRefCounted_82214F08(ctx, base);
  }

  void SetString() const {
    EnterInline(112, false);
    const auto flag = ctx.r4.u8;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(flag, 0, ctx.xer);
    const auto string = fable2_ui_font_select_string(flag);
    ctx.r11.s64 = string.pool;
    ctx.r4.s64 = string.address;
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ConstructRefCounted_8222CF18, 0x82BFFA10);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(ProcessGrowBitArray_821EC668, 0x82BFFA1C);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, 0x82BFFA24);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, false);
  }

  void OpenOptions() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    for (uint32_t offset = 0; offset < 12; offset += 4) {
      ctx.r3.u64 = ctx.r31.u64 + offset;
      Call(AtomicIncrement3_821F7798, 0x82C012E8 + offset * 2);
    }
    ctx.r11.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_font_clear_options(base, ctx.r31.u32);
    LeaveInline(96, false);
  }

  void AllocateChild(uint8_t kind, PPCFunc* construct, uint32_t allocate, uint32_t initialize) const {
    const bool binding = kind == 2;
    const uint32_t frame = binding ? 112 : 96;
    EnterInline(frame, binding);
    ctx.r31.u64 = ctx.r3.u64;
    const auto allocation = fable2_ui_font_begin_allocation(base, ctx.r31.u32, kind);
    ctx.r3.u64 = allocation.size;
    if (kind == 0) {
      ctx.r11.s64 = kTypeBase;
      ctx.r10.u64 = 0;
      ctx.r9.s64 = allocation.descriptor;
    } else if (binding) {
      ctx.r11.s64 = kTypeBase;
      ctx.r30.u64 = 0;
      ctx.r10.s64 = allocation.descriptor;
    } else {
      ctx.r11.u64 = 0;
    }
    Call(Allocate_OrDbgBreak_8221F388, allocate);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    const bool allocated = ctx.r3.u32 != 0;
    if (allocated) Call(construct, initialize);
    if (binding) {
      if (!allocated) ctx.r3.u64 = ctx.r30.u64;
      ctx.r11.s64 = -2101346304;
      ctx.r10.s64 = fable2_ui_font_bind_child(base, ctx.r31.u32, ctx.r3.u32);
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82C08530, 0x82C00280);
    } else {
      ctx.r11.u64 = allocated ? ctx.r3.u64 : 0;
      fable2_ui_font_set_child(base, ctx.r31.u32, allocation.slot, ctx.r11.u32);
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(frame, binding);
  }

  void DropChild(bool deleting, uint32_t destroy, uint32_t free_child, uint32_t free_self) const {
    if (deleting) Enter(__savegprlr_29, 0x82C00378, 112);
    else EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTypeBase;
    if (deleting) ctx.r29.u64 = ctx.r4.u64;
    const auto child = fable2_ui_font_begin_drop(base, ctx.r31.u32, 0);
    ctx.r10.s64 = child.descriptor;
    ctx.r30.u64 = child.member;
    ctx.cr6.compare<uint32_t>(child.member, 0, ctx.xer);
    if (child.member) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82C1B180, destroy);
      ctx.r3.u64 = ctx.r30.u64;
      Call(Free_Thunk_824FE010, free_child);
    }
    ctx.r11.u64 = 0;
    fable2_ui_font_set_child(base, ctx.r31.u32, 4, 0);
    if (deleting) {
      ctx.r10.u64 = ctx.r29.u32 & 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.r10.u32) {
        Call(Free_Thunk_824FE010, free_self);
        ctx.r3.u64 = ctx.r31.u64;
      }
      Leave(__restgprlr_29, 112);
    } else {
      LeaveInline(112, true);
    }
  }

  void DropInterface(uint8_t kind, PPCFunc* destroy, uint32_t drop, uint32_t free) const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r11.s64 = kind == 1 ? -2113929216 : kTypeBase;
    const auto child = fable2_ui_font_begin_drop(base, ctx.r31.u32, kind);
    ctx.r10.s64 = child.descriptor;
    ctx.r3.u64 = child.member;
    Call(destroy, drop);
    const auto released = fable2_ui_font_end_drop(base, ctx.r31.u32, kind);
    ctx.r9.s64 = kTypeBase;
    ctx.r8.s64 = kTypeBase;
    ctx.r7.s64 = released.interface;
    ctx.r6.s64 = released.descriptor;
    const uint32_t deleting = ctx.r30.u32 & 1;
    ctx.r5.u64 = kind == 1 ? deleting : 0;
    if (kind != 1) ctx.r4.u64 = deleting;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(deleting, 0, ctx.xer);
    if (deleting) {
      Call(Free_Thunk_824FE010, free);
      ctx.r3.u64 = ctx.r31.u64;
    }
    LeaveInline(112, true);
  }

  void Release(uint32_t slot) const {
    const auto release = fable2_ui_font_release_reference(base, ctx.r3.u32, slot);
    ctx.r11.s64 = release.count;
    ctx.xer.ca = release.count >= 0;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (release.count != 0) return;
    ctx.r3.u64 = release.call.object;
    ctx.cr6.compare<uint32_t>(release.call.object, 0, ctx.xer);
    if (release.call.object) {
      ctx.r4.u64 = 1;
      Indirect(release.call, 0);
    }
  }

  void BindInterface() const {
    Enter(__savegprlr_29, 0x82C00768, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    fable2_ui_font_initialize_interface(base, ctx.r31.u32);
    if (ctx.r30.u32) {
      const auto retain = fable2_ui_font_interface_call(base, ctx.r30.u32, 0);
      ctx.r3.u64 = ctx.r30.u64;
      Indirect(retain, 0x82C007A0);
    }
    const auto previous = fable2_ui_font_member_call(base, ctx.r31.u32);
    ctx.r3.u64 = previous.object;
    ctx.cr6.compare<uint32_t>(previous.object, 0, ctx.xer);
    if (previous.object) Indirect(previous, 0x82C007BC);
    fable2_ui_font_store_interface(base, ctx.r31.u32, ctx.r29.u32, ctx.r30.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 112);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)       \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    FontCall{{ctx, base}}.operation(__VA_ARGS__);         \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiFontResources.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
