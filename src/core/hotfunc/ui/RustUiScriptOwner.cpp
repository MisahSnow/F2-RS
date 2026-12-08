#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"

DECLARE_REX_FUNC(sub_82BC7D80);
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptOwner.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(StringCopyN_822CD828);
DECLARE_REX_FUNC(HashCstring_82188CF0);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);

DECLARE_REX_FUNC(sub_82BCA948);
DECLARE_REX_FUNC(ProcessAndIterateLinkedList_82BCC6F0);

namespace {
struct OwnerScriptReset { uint32_t stack, frame; };
struct OwnerCollection { uint32_t items, count, bytes; uint64_t end; };

extern "C" {
uint32_t fable2_ui_owner_label_row(uint8_t*, uint32_t, uint32_t);
bool fable2_ui_owner_label_range(uint8_t*, uint32_t, int32_t, uint32_t);
OwnerScriptReset fable2_ui_reset_owner_script(uint8_t*, uint32_t);
OwnerCollection fable2_ui_widget_collection(uint8_t*, uint32_t);
void fable2_ui_clear_widget_owner_name(uint8_t*, uint32_t, uint32_t);
void fable2_ui_clear_indexed_data(uint8_t*, uint32_t);
}

struct ScriptOwner : fable2::ui::GuestFrame {
  bool HashLabel(uint32_t copy, uint32_t hash) const {
    ctx.r5.u64 = 16;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(StringCopyN_822CD828, copy);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(HashCstring_82188CF0, hash);
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, ctx.r3.u32, ctx.xer);
    return ctx.cr6.eq;
  }

  void FindOwnerLabel() const {
    Enter(__savegprlr_25, 0x82BAFF30, 176);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r28.u64 = 0;
    ctx.r5.u64 = 16;
    ctx.r4.u64 = 0;
    REX_STORE_U8(ctx.r1.u32 + 80, 0);
    ctx.r3.u64 = ctx.r1.u64 + 81;
    ctx.r25.u64 = ctx.r6.u64;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BAFF5C);
    ctx.r26.u64 = ctx.r25.u8;
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r31.u64 = 0;
      do {
        ctx.r11.u64 = uint32_t((ctx.r31.u32 + ctx.r30.u32) * 32);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
        const uint32_t row =
            fable2_ui_owner_label_row(base, ctx.r29.u32, ctx.r31.u32 + ctx.r30.u32);
        ctx.r4.u64 = (ctx.r11.u64 + ctx.r10.u64) & 0xffffffff00000000ull;
        ctx.r4.u32 = row;
        if (HashLabel(0x82BAFF88, 0x82BAFF90)) {
          ctx.r3.u64 = ctx.r28.u64;
          Leave(__restgprlr_25, 176);
          return;
        }
        ctx.r11.u64 = ctx.r31.u64 + 1;
        ctx.r28.u64 = ctx.r11.u8;
        ctx.r31.u64 = ctx.r28.u64;
        ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r26.u32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 28);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r25.u64;
    } else {
      // The original polls the same fallback block until it can return a match.
      for (;;) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (ctx.cr6.eq) continue;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
        if (ctx.cr6.gt) continue;
        ctx.r10.u64 = ctx.r30.u64 + ctx.r26.u64;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
        if (!fable2_ui_owner_label_range(base, ctx.r31.u32, ctx.r30.s32, ctx.r26.u32)) continue;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
        if (HashLabel(0x82BAFFEC, 0x82BAFFF4)) break;
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r3.u64 = ctx.r11.u8;
    }
    Leave(__restgprlr_25, 176);
  }

  void Free(uint64_t buffer, uint64_t size, uint32_t resume) const {
    Call(GetSingleton_82BA8718, resume);
    ctx.r4.u64 = buffer;
    ctx.r5.u64 = size;
    Call(ProcessIndexedRegion_82BA9068, resume + 12);
  }

  void ResetOwnerScript() const {
    ctx.r11.s64 = -2113929216;
    ctx.r9.s64 = ctx.r11.s64 + 7796;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
    REX_STORE_U32(ctx.r29.u32, ctx.r9.u32);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r8.u32 + 100);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    Call(ProcessAndIterateLinkedList_82BCC6F0, 0x82BB11B4);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BCA948, 0x82BB11C0);
    ctx.r27.u64 = 0;
    REX_STORE_U32(ctx.r31.u32 + 96, 0);
    do {
      const auto reset = fable2_ui_reset_owner_script(base, ctx.r31.u32);
      ctx.r11.u64 = reset.frame;
      ctx.r10.s64 = -2101542912;
      ctx.r5.u64 = 0;
      ctx.r4.s64 = ctx.r10.s64 - 32472;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r9.u64 = reset.stack;
      Call(ProcessAndSetjmp_822C0568, 0x82BB11F4);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    } while (!ctx.cr6.eq);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC7D80, 0x82BB1204);
  }

  void ReleaseOwnedEntries(bool second) const {
    auto& descriptor = second ? ctx.r31 : ctx.r30;
    auto& cursor = second ? ctx.r28 : ctx.r31;
    auto& item = second ? ctx.r26 : ctx.r28;
    descriptor.u64 = ctx.r29.u64 + (second ? 72 : 24);
    auto items = fable2_ui_widget_collection(base, descriptor.u32);
    ctx.r10.u64 = items.bytes;
    ctx.r11.u64 = items.items;
    ctx.r9.u64 = items.end;
    cursor.s64 = static_cast<int32_t>(items.items);
    ctx.cr6.compare<uint32_t>(cursor.u32, ctx.r9.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      item.u64 = REX_LOAD_U32(cursor.u32);
      Free(item.u64, 24, second ? 0x82BB127C : 0x82BB122C);
      items = fable2_ui_widget_collection(base, descriptor.u32);
      cursor.u64 += 4;
      if (second) {
        ctx.r11.u64 = items.bytes;
        ctx.r10.u64 = items.end;
      } else {
        ctx.r10.u64 = items.bytes;
        ctx.r11.u64 = items.items;
        ctx.r9.u64 = items.end;
      }
      ctx.cr6.compare<uint32_t>(cursor.u32, uint32_t(items.end), ctx.xer);
    }
  }

  void ReleaseOwnedArray(PPCRegister& descriptor, PPCRegister& size, PPCRegister& buffer,
                         uint32_t resume) const {
    uint32_t address = descriptor.u32;
    REX_STORE_U32(address + 40, 0);
    size.u64 = REX_LOAD_U32(address + 36);
    buffer.u64 = REX_LOAD_U32(address + 32);
    Free(buffer.u64, uint32_t(size.u32 * 4), resume);
    fable2_ui_clear_indexed_data(base, address);
  }

  void ReleaseOwnerName(uint32_t offset, uint32_t resume) const {
    ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + offset);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + offset + 6);
    ctx.r30.u64 = ctx.r11.u64 + 1;
    Free(ctx.r31.u64, ctx.r30.u64, resume);
    fable2_ui_clear_widget_owner_name(base, ctx.r29.u32, offset);
  }

  void DestroyScriptOwner() const {
    Enter(__savegprlr_26, 0x82BB1188, 144);
    ctx.r29.u64 = ctx.r3.u64;
    ResetOwnerScript();
    ReleaseOwnedEntries(false);
    ReleaseOwnedEntries(true);
    ReleaseOwnedArray(ctx.r31, ctx.r28, ctx.r26, 0x82BB12B4);
    ReleaseOwnedArray(ctx.r30, ctx.r31, ctx.r28, 0x82BB12D8);
    ReleaseOwnerName(16, 0x82BB1304);
    ReleaseOwnerName(8, 0x82BB1334);
    ctx.r11.s64 = -2112880640;
    ctx.r10.s64 = ctx.r11.s64 - 10688;
    REX_STORE_U32(ctx.r29.u32, ctx.r10.u32);
    Leave(__restgprlr_26, 144);
  }
};
}  // namespace

#define UI_CALLEE(...)
#define UI_ENTRY(address, symbol, operation) \
  extern "C" REX_FUNC(symbol) {              \
    if (fable2::functrace::enabled()) {        \
      __imp__##symbol(ctx, base);             \
      return;                                \
    }                                        \
    ScriptOwner{{ctx, base}}.operation();    \
  }
#include "RustUiScriptOwner.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
