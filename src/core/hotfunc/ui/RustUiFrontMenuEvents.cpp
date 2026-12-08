#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <atomic>
#include <bit>
#include <exception>

#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiFrontMenuEvents.inc"
#undef UI_CALLEE
#undef UI_HOOK

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(CopyAssign_RefCounted_821F0108);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1726_82301D40);
DECLARE_REX_FUNC(ProcessAndVcallAndClear3_822ADE08);
DECLARE_REX_FUNC(ReleaseGlobalRef_821C6868);
DECLARE_REX_FUNC(StrCmp_Signed_8226D7A8);
DECLARE_REX_FUNC(sub_826CBA78);

namespace {

constexpr int64_t kMenu = -2092367872;
constexpr int64_t kLocale = -2093875200;
constexpr int64_t kDialogs = -2092302336;
constexpr int64_t kText = -2113077248;
constexpr int64_t kHelp = -2113208320;
constexpr int64_t kEmpty = -2113929216 + 3224;

enum class EventStep : uint8_t {
  LocaleChanged, OpenOverlay, CloseOverlay, BeginButton, MatchButton, ActivateButton
};

struct MenuAction {
  int64_t label;
  uint32_t compare_return;
  uint8_t action;
};

struct EmptyMenuLabelComparison {
  uint64_t cursor, difference;
  uint32_t right_byte;
  bool equal;
};

struct LocaleSelection {
  uint32_t requested, previous;
  uint64_t difference;
  uint32_t difference_clz;
  bool changed;
};

struct MenuUserMask {
  uint32_t index, enabled, flag;
  bool matches;
};

struct MenuSaveSpan {
  uint32_t first, end;
  uint64_t bytes;
  int32_t count;
  bool carry;
};

struct MenuSaveLimit {
  uint64_t difference;
  int32_t signed_mask;
  uint64_t count;
  bool carry;
};

struct MenuSaveTemplate {
  uint32_t descriptor, widget, old_value, value, depth;
  bool dirty;
};

struct QueuePending {
  uint32_t expected, previous;
  uint64_t remaining;
  bool stored;
};

using EventCallback = uint8_t (*)(void*, EventStep, const MenuAction*);
using LocaleElementCallback = bool (*)(void*, uint64_t, uint32_t, uint32_t, bool);
using SaveRowCallback = bool (*)(void*, uint32_t, uint64_t);

extern "C" {
void fable2_ui_front_menu_event(uint32_t, void*, EventCallback);
EmptyMenuLabelComparison fable2_ui_front_menu_compare_label(uint8_t*, uint64_t, uint64_t);
LocaleSelection fable2_ui_front_menu_locale(uint8_t*, uint32_t);
MenuUserMask fable2_ui_front_menu_user_mask(uint8_t*);
void fable2_ui_front_menu_refresh_locale_elements(uint8_t*, uint32_t, void*, LocaleElementCallback);
void fable2_ui_front_menu_reset_confirmation(uint8_t*, uint32_t);
void fable2_ui_front_menu_set_confirmation(uint8_t*, uint32_t, bool);
MenuSaveSpan fable2_ui_front_menu_save_span(uint8_t*, uint32_t);
MenuSaveLimit fable2_ui_front_menu_save_limit(int32_t);
uint32_t fable2_ui_front_menu_save_layout(uint32_t);
MenuSaveTemplate fable2_ui_front_menu_save_template(uint8_t*, uint32_t);
void fable2_ui_front_menu_visit_save_rows(uint8_t*, uint32_t, uint32_t, void*, SaveRowCallback);
QueuePending fable2_ui_render_queue_release(uint8_t*, uint32_t, uint64_t);
}

struct FrontMenuEventCall : fable2::ui::GuestFrame {
  struct Invocation {
    const FrontMenuEventCall& handler;
    std::exception_ptr failure;
  };

  uint32_t Field(uint32_t object, uint32_t offset) const {
    return REX_LOAD_U32(object + offset);
  }

  void Store(uint32_t object, uint32_t offset, uint32_t value) const {
    REX_STORE_U32(object + offset, value);
  }

  void Jump(uint32_t target, uint32_t resume) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    ctx.r11.u64 = Field(object, 0);
    ctx.r10.u64 = Field(ctx.r11.u32, slot);
    Jump(ctx.r10.u32, resume);
  }

  void DisplayConfirmation(bool open) const {
    ctx.r11.s64 = -2092367872;
    ctx.r10.s64 = -2092302336;
    ctx.r6.u64 = 0;
    ctx.r5.u64 = ctx.r10.u64 - (open ? 30944 : 30948);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r11.u64 = Field(ctx.r11.u32, 26920);
    ctx.r9.u64 = Field(ctx.r11.u32, 8);
    ctx.r4.u64 = Field(ctx.r9.u32, 80);
    Call(ProcessAndProcessAndProcess2485_82306098, open ? 0x826C83E4 : 0x826C8420);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndVcallAndClear3_822ADE08, open ? 0x826C83EC : 0x826C8428);
  }

  void ShowLocaleProgress() const {
    const auto selection = fable2_ui_front_menu_locale(base, ctx.r31.u32);
    ctx.r11.s64 = -2093875200;
    ctx.r10.u64 = selection.requested;
    ctx.r9.s64 = -2113077248;
    ctx.r29.u64 = ctx.r11.u64 - 26692;
    ctx.r4.u64 = ctx.r9.u64 - 11424;
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r11.u64 = selection.previous;
    ctx.r8.u64 = selection.difference;
    ctx.r7.u64 = selection.difference_clz;
    ctx.r6.u64 = !selection.changed;
    ctx.r25.u64 = selection.changed;
    Call(ConstructRefCounted_8222CF18, 0x826C81F4);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 84;
    Call(ProcessAndProcessAndProcess1726_82301D40, 0x826C8200);
    ctx.r26.s64 = -2092367872;
    ctx.r3.u64 = Field(ctx.r26.u32, 26920);
    ctx.r5.u64 = Field(ctx.r3.u32, 0);
    ctx.r4.u64 = Field(ctx.r5.u32, 20);
    Jump(ctx.r4.u32, 0x826C8218);
    ctx.r11.u64 = Field(ctx.r26.u32, 26920);
    ctx.r9.s64 = -2093613056;
    ctx.r10.u64 = Field(ctx.r3.u32, 4);
    ctx.r5.u64 = 15;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r7.u64 = ctx.r10.u64 + 160;
    ctx.r8.u64 = Field(ctx.r11.u32, 8);
    ctx.r6.u64 = Field(ctx.r9.u32, static_cast<uint32_t>(-15616));
    ctx.r3.u64 = Field(ctx.r8.u32, 36);
    Call(sub_8235D988, 0x826C8240);
    ctx.r3.u64 = Field(ctx.r31.u32, 8);
    Call(Locale_SetActiveByIndex_82373D60, 0x826C8248);
  }

  void PersistLocaleSelection() const {
    ctx.r7.s64 = -2092367872;
    ctx.r31.u64 = Field(ctx.r7.u32, 26932);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess479_82CBC150, 0x826C8258);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = 0;
    Call(sub_82BEF9C0, 0x826C826C);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r11.u64 = Field(ctx.r29.u32, 24);
    Jump(ctx.r11.u32, 0x826C8284);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r4.u64 = ctx.r27.u64;
    Call(sub_82BEF9C0, 0x826C8298);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = 1676148736;
      Store(ctx.r1.u32, 144, ctx.r3.u32);
      ctx.r10.u64 = 6;
      Store(ctx.r1.u32, 148, ctx.r28.u32);
      ctx.r9.u64 = ctx.r11.u64 | 16382;
      REX_STORE_U8(ctx.r1.u32 + 136, ctx.r10.u8);
      ctx.r6.u64 = 0;
      Store(ctx.r1.u32, 128, ctx.r9.u32);
      ctx.r5.u64 = ctx.r1.u64 + 112;
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82CFAD18, 0x826C82D0);
    }
    ctx.r11.u64 = Field(ctx.r29.u32, 28);
    ctx.r3.u64 = ctx.r28.u64;
    Jump(ctx.r11.u32, 0x826C82E0);
  }

  static bool RefreshLocaleElement(void* opaque, uint64_t cursor, uint32_t end,
                                   uint32_t element, bool first) noexcept {
    auto& call = *static_cast<Invocation*>(opaque);
    auto& self = call.handler;
    auto& regs = self.ctx;
    try {
      regs.r31.u64 = cursor;
      if (first) regs.r9.u64 = end;
      else regs.r11.u64 = end;
      regs.cr6.compare<uint32_t>(regs.r31.u32, end, regs.xer);
      if (regs.cr6.eq) return true;

      regs.r29.u64 = element;
      regs.cr6.compare<uint32_t>(element, 0, regs.xer);
      if (regs.cr6.eq) return true;
      regs.r3.u64 = regs.r29.u64;
      self.Invoke(element, 8, 0x826C8360);
      regs.cr6.compare<int32_t>(regs.r3.s32, 5, regs.xer);
      if (regs.cr6.eq) {
        regs.r3.u64 = regs.r29.u64;
        regs.r4.u64 = self.Field(element, 188);
        self.Call(ProcessAndComputeFloat_82818638, 0x826C8374);
      }
      return true;
    } catch (...) {
      call.failure = std::current_exception();
      return false;
    }
  }

  void RefreshLocalizedElements() const {
    ctx.r3.u64 = Field(ctx.r30.u32, 20);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    Invoke(ctx.r3.u32, 12, 0x826C8314);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    Invoke(ctx.r3.u32, 28, 0x826C832C);
    ctx.r28.u64 = ctx.r3.u64 + 12;
    Invocation call{*this, {}};
    fable2_ui_front_menu_refresh_locale_elements(base, ctx.r28.u32, &call, RefreshLocaleElement);
    if (call.failure) std::rethrow_exception(call.failure);
  }

  void LocaleChanged() const {
    ShowLocaleProgress();
    PersistLocaleSelection();
    ctx.r11.u64 = ctx.r25.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kMenu;
      ctx.r3.u64 = Field(ctx.r11.u32, 29136);
      Call(sub_8230B708, 0x826C82F8);
    }

    RefreshLocalizedElements();
    ctx.r3.u64 = ctx.r30.u64;
    Invoke(ctx.r30.u32, 28, 0x826C8398);
    ctx.r11.u64 = Field(ctx.r26.u32, 26920);
    ctx.r9.u64 = Field(ctx.r11.u32, 8);
    ctx.r3.u64 = Field(ctx.r9.u32, 36);
    Call(sub_8235DA58, 0x826C83A8);
    DropLocalized(84, 0x826C83B0);
  }

  void BeginButton() const {
    ctx.r28.u64 = Field(ctx.r31.u32, 0);
    ctx.r31.s64 = kEmpty;
  }

  bool MatchButton(const MenuAction& action) const {
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    ctx.r11.s64 = kText;
    if (action.action == 3) ctx.r29.s64 = action.label;
    if (ctx.cr6.eq) {
      const auto comparison = fable2_ui_front_menu_compare_label(base, action.label, ctx.r31.u64);
      ctx.r10.u64 = comparison.cursor;
      ctx.r9.u64 = comparison.difference;
      ctx.r8.u64 = comparison.right_byte;
      ctx.r11.u64 = comparison.equal;
      if (action.action == 4) ctx.r31.s64 = action.label;
    } else {
      if (action.action == 4) ctx.r31.s64 = action.label;
      ctx.r4.s64 = action.label;
      ctx.r3.u64 = Field(ctx.r28.u32, 0);
      Call(StrCmp_Signed_8226D7A8, action.compare_return);
      if (action.action < 3) ctx.r10.u64 = std::countl_zero(ctx.r3.u32);
      ctx.r11.u64 = ctx.r3.u32 == 0;
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void DropLocalized(uint32_t slot, uint32_t resume) const {
    ctx.r3.u64 = ctx.r1.u64 + slot;
    Call(ReleaseGlobalRef_821C6868, resume);
  }

  void Localize(uint32_t slot, uint32_t resume) const {
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + slot;
    Call(ProcessAndProcessAndProcess1726_82301D40, resume);
  }

  struct DialogPair {
    int64_t first_pool, second_pool;
    int32_t first_offset, second_offset;
    uint32_t first_resume, second_resume, show_resume;
    uint8_t first_input, first_output, second_input, second_output;
    bool first_construct, second_construct, modal;
  };

  void DialogText(int64_t address, uint32_t slot, bool construct, uint32_t resume) const {
    ctx.r4.s64 = address;
    if (construct) ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + slot;
    Call(construct ? ConstructRefCounted_8222CF18 : CopyAssign_RefCounted_821F0108, resume);
  }

  void ShowDialogPair(const DialogPair& dialog, PPCRegister& table, PPCRegister& first) const {
    ctx.r11.s64 = dialog.first_pool;
    table.u64 = Field(ctx.r30.u32, 0);
    DialogText(dialog.first_pool + dialog.first_offset, dialog.first_input, dialog.first_construct,
               dialog.first_resume);
    Localize(dialog.first_output, dialog.first_resume + 12);
    ctx.r10.s64 = dialog.second_pool;
    first.u64 = ctx.r3.u64;
    DialogText(dialog.second_pool + dialog.second_offset, dialog.second_input, dialog.second_construct,
               dialog.second_resume);
    Localize(dialog.second_output, dialog.second_resume + 12);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r9.u64 = Field(table.u32, 32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = first.u64;
    ctx.r6.u64 = dialog.modal;
    ctx.r7.u64 = 0;
    Jump(ctx.r9.u32, dialog.show_resume);
    DropLocalized(dialog.second_output, dialog.show_resume + 8);
    DropLocalized(dialog.first_output, dialog.show_resume + 16);
  }

  void PrimaryConfirmation(bool access) const {
    const DialogPair dialog = access
        ? DialogPair{kDialogs, kDialogs, -20320, -20328, 0x826C8500, 0x826C8520, 0x826C854C,
                     92, 88, 96, 84, false, false, false}
        : DialogPair{kDialogs, kDialogs, -20312, -20328, 0x826C86AC, 0x826C86CC, 0x826C86F8,
                     96, 84, 92, 88, false, false, false};
    ShowDialogPair(dialog, ctx.r31, ctx.r29);
    ctx.r8.u64 = 0;
    ctx.r7.u64 = 2;
    fable2_ui_front_menu_set_confirmation(base, ctx.r30.u32, false);
  }

  void LowCapacity() const {
    ctx.r11.s64 = kDialogs;
    ctx.r31.u64 = Field(ctx.r30.u32, 20);
    DialogText(kDialogs - 20424, 96, false, 0x826C864C);
    ctx.r4.u64 = ctx.r31.u64;
    Call(sub_823F8C30, 0x826C8654);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = Field(ctx.r30.u32, 20);
    Call(sub_823F9140, 0x826C8660);
    ctx.r10.u64 = 2;
    ctx.r11.u64 = Field(ctx.r28.u32, 26920);
    ctx.r9.s64 = kDialogs;
    Store(ctx.r30.u32, 24, ctx.r10.u32);
    ctx.r6.u64 = 0;
    ctx.r5.u64 = ctx.r9.u64 - 20340;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r8.u64 = Field(ctx.r11.u32, 8);
    ctx.r4.u64 = Field(ctx.r8.u32, 80);
    Call(ProcessAndProcessAndProcess2485_82306098, 0x826C8688);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndVcallAndClear3_822ADE08, 0x826C8690);
  }

  void StartNewGame() const {
    const auto mask = fable2_ui_front_menu_user_mask(base);
    ctx.r29.s64 = kMenu;
    ctx.r24.u64 = 1;
    ctx.r4.u64 = mask.index;
    ctx.r11.u64 = mask.enabled;
    ctx.r10.u64 = mask.flag;
    ctx.r9.u64 = mask.enabled & mask.flag;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!mask.matches) {
      PrimaryConfirmation(false);
      return;
    }
    ctx.r28.s64 = kMenu;
    ctx.r5.u64 = 1;
    ctx.r11.u64 = Field(ctx.r28.u32, 26920);
    ctx.r11.u64 = Field(ctx.r11.u32, 12);
    ctx.r31.u64 = Field(ctx.r11.u32, 40);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_824E5398, 0x826C84E0);
    ctx.r10.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      PrimaryConfirmation(true);
      return;
    }

    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = Field(ctx.r29.u32, 26932);
    Call(sub_824E68C8, 0x826C8584);
    ctx.r11.s64 = kLocale;
    ctx.r11.u64 = Field(ctx.r11.u32, static_cast<uint32_t>(-27432));
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r11.u32, ctx.xer);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    if (ctx.cr6.lt) {
      LowCapacity();
      return;
    }
    const DialogPair ready{kDialogs, -2113142784, -20316, -30552,
                           0x826C85A8, 0x826C85CC, 0x826C85F8,
                           96, 84, 92, 88, false, true, true};
    ShowDialogPair(ready, ctx.r28, ctx.r27);
    REX_STORE_U8(ctx.r30.u32 + 100, ctx.r24.u8);
    ctx.r11.u64 = Field(ctx.r29.u32, 26932);
    ctx.r4.u64 = ctx.r1.u64 + 88;
    Store(ctx.r1.u32, 88, ctx.r11.u32);
    ctx.r3.u64 = ctx.r31.u64 + 2028;
    Call(sub_824ED700, 0x826C8620);
    ctx.r31.u64 = 0;
    ctx.r8.u64 = 2;
    fable2_ui_front_menu_set_confirmation(base, ctx.r30.u32, true);
  }

  bool LoadSaveOptions() const {
    ctx.r28.u64 = ctx.r30.u64 + 68;
    ctx.r3.u64 = ctx.r28.u64;
    Call(sub_823A1CF0, 0x826C8794);
    ctx.r27.u64 = ctx.r30.u64 + 84;
    ctx.r3.u64 = ctx.r27.u64;
    Call(sub_8247D240, 0x826C87A0);

    const auto mask = fable2_ui_front_menu_user_mask(base);
    ctx.r26.s64 = kMenu;
    ctx.r24.u64 = 1;
    ctx.r31.u64 = 0;
    ctx.r29.s64 = kMenu;
    ctx.r4.u64 = mask.index;
    ctx.r10.u64 = mask.flag;
    ctx.r11.u64 = mask.enabled;
    ctx.r9.u64 = mask.enabled & mask.flag;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!mask.matches) return true;

    ctx.r11.u64 = Field(ctx.r29.u32, 26920);
    ctx.r5.u64 = 0;
    ctx.r11.u64 = Field(ctx.r11.u32, 12);
    ctx.r3.u64 = Field(ctx.r11.u32, 40);
    Call(sub_824E5398, 0x826C87E0);
    ctx.r10.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;

    Store(ctx.r30.u32, 60, 0);
    ctx.r6.u64 = ctx.r27.u64;
    ctx.r11.u64 = Field(ctx.r29.u32, 26920);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = Field(ctx.r26.u32, 26932);
    ctx.r11.u64 = Field(ctx.r11.u32, 12);
    ctx.r3.u64 = Field(ctx.r11.u32, 40);
    Call(sub_824E6728, 0x826C880C);
    return true;
  }

  void ShowContinueError(bool unavailable) const {
    const DialogPair dialog = unavailable
        ? DialogPair{kDialogs, kDialogs, -20300, -20328, 0x826C88FC, 0x826C891C, 0x826C8948,
                     96, 84, 92, 88, false, false, false}
        : DialogPair{kDialogs, kDialogs, -20304, -20328, 0x826C8C30, 0x826C8C50, 0x826C8C7C,
                     96, 84, 92, 88, false, false, false};
    if (unavailable) {
      ShowDialogPair(dialog, ctx.r31, ctx.r29);
      ctx.r31.u64 = 0;
    } else {
      ShowDialogPair(dialog, ctx.r29, ctx.r28);
    }
    fable2_ui_front_menu_reset_confirmation(base, ctx.r30.u32);
  }

  void ShowSaveProgress() const {
    ctx.r11.s64 = kHelp;
    DialogText(kHelp + 19784, 96, true, 0x826C8834);
    Localize(84, 0x826C8840);
    ctx.r3.u64 = Field(ctx.r29.u32, 26920);
    ctx.r10.u64 = Field(ctx.r3.u32, 0);
    ctx.r9.u64 = Field(ctx.r10.u32, 20);
    Jump(ctx.r9.u32, 0x826C8854);
    ctx.r11.u64 = Field(ctx.r29.u32, 26920);
    ctx.r10.u64 = Field(ctx.r3.u32, 4);
    ctx.r8.s64 = -2093613056;
    ctx.r5.u64 = 15;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r7.u64 = ctx.r10.u64 + 160;
    ctx.r3.u64 = Field(ctx.r11.u32, 8);
    ctx.r6.u64 = Field(ctx.r8.u32, static_cast<uint32_t>(-15616));
    ctx.r3.u64 = Field(ctx.r3.u32, 36);
    Call(sub_8235D988, 0x826C887C);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = Field(ctx.r26.u32, 26932);
    Call(sub_826C9918, 0x826C8888);
    ctx.r11.u64 = Field(ctx.r29.u32, 26920);
    ctx.r11.u64 = Field(ctx.r11.u32, 8);
    ctx.r3.u64 = Field(ctx.r11.u32, 36);
    Call(sub_8235DA58, 0x826C8898);
  }

  void IncrementLoadRequest() const {
    ctx.r11.s64 = kMenu;
    Store(ctx.r1.u32, 80, ctx.r31.u32);
    ctx.r8.u64 = ctx.r11.u64 + 28340;
    do {
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.r9.u64 = REX_CHECK_GLOBAL_LOCK();
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.msr = (ctx.r13.u32 & 0x8020) | (ctx.msr & ~0x8020);
      REX_ENTER_GLOBAL_LOCK();
      const auto result = fable2_ui_render_queue_release(base, ctx.r8.u32, 1);
      ctx.reserved.u32 = result.expected;
      ctx.r10.u64 = result.remaining;
      ctx.cr0.lt = false;
      ctx.cr0.gt = false;
      ctx.cr0.eq = result.stored;
      ctx.cr0.so = ctx.xer.so;
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.msr = (ctx.r9.u32 & 0x8020) | (ctx.msr & ~0x8020);
      REX_LEAVE_GLOBAL_LOCK();
    } while (!ctx.cr0.eq);
  }

  void OfferSingleSave() const {
    ctx.r10.u64 = Field(ctx.r30.u32, 136);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r10.u32 + 24);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r29.u32, 26920);
      ctx.r5.u64 = ctx.r10.u64 + 12;
      ctx.r4.u64 = Field(ctx.r30.u32, 72);
      ctx.r11.u64 = Field(ctx.r11.u32, 8);
      ctx.r3.u64 = Field(ctx.r11.u32, 80);
      Call(sub_8237A2D8, 0x826C88D8);
      DropLocalized(84, 0x826C88E0);
      return;
    }

    IncrementLoadRequest();
    ctx.r11.u64 = Field(ctx.r30.u32, 136);
    ctx.r7.u64 = Field(ctx.r11.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.s64 = kMenu;
      ctx.r4.u64 = ctx.r7.u32;
      ctx.r6.u64 = 0;
      ctx.r3.u64 = ctx.r1.u64 + 88;
      ctx.r5.u64 = Field(ctx.r10.u32, 26816);
      Call(sub_82339610, 0x826C89C0);
    } else {
      ctx.r11.s64 = kHelp;
      DialogText(kHelp + 19820, 96, true, 0x826C89D8);
      Localize(88, 0x826C89E4);
    }
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndReplaceRefCounted_822B85C8, 0x826C89F0);
    DropLocalized(88, 0x826C89F8);
    ctx.r11.s64 = kDialogs;
    ctx.r28.u64 = ctx.r1.u64 + 80;
    ctx.r29.u64 = Field(ctx.r30.u32, 0);
    DialogText(kDialogs - 20328, 96, false, 0x826C8A10);
    Localize(88, 0x826C8A1C);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r10.u64 = Field(ctx.r29.u32, 32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.u64 = 0;
    ctx.r7.u64 = 0;
    Jump(ctx.r10.u32, 0x826C8A3C);
    DropLocalized(88, 0x826C8A44);
    fable2_ui_front_menu_reset_confirmation(base, ctx.r30.u32);
    DropLocalized(80, 0x826C8A58);
    DropLocalized(84, 0x826C8A60);
  }

  void RefreshSaveTemplates() const {
    ctx.r11.s64 = kDialogs;
    ctx.r27.s64 = kDialogs;
    ctx.r25.u64 = ctx.r11.u64 - 20408;
    ctx.r29.u64 = ctx.r25.u64 + 4;
    do {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r23.u64 = Field(ctx.r30.u32, 20);
      ctx.r3.u64 = ctx.r1.u64 + 96;
      Call(CopyAssign_RefCounted_821F0108, 0x826C8AEC);
      ctx.r4.u64 = ctx.r23.u64;
      Call(sub_823F8C30, 0x826C8AF4);
      const auto icon = fable2_ui_front_menu_save_template(base, ctx.r3.u32);
      if (icon.depth >= 1) ctx.r11.u64 = icon.descriptor;
      if (icon.depth >= 2) ctx.r11.u64 = icon.widget;
      if (icon.depth == 3) {
        ctx.r10.u64 = icon.value;
        ctx.r9.u64 = icon.old_value;
      }
      ctx.r29.u64 += 4;
      ctx.r11.u64 = ctx.r25.u64 + 28;
      ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  static bool AppendSaveRow(void* opaque, uint32_t index, uint64_t slot) noexcept {
    auto& call = *static_cast<Invocation*>(opaque);
    auto& self = call.handler;
    auto& regs = self.ctx;
    try {
      regs.r11.u64 = slot - index;
      regs.r4.u64 = regs.r31.u64;
      regs.r3.u64 = regs.r30.u64;
      regs.r5.u64 = self.Field(regs.r26.u32, 26932);
      regs.r6.u64 = slot;
      self.Call(sub_826C9828, 0x826C8B7C);
      ++regs.r31.u64;
      regs.cr6.compare<uint32_t>(regs.r31.u32, regs.r29.u32, regs.xer);
      return true;
    } catch (...) {
      call.failure = std::current_exception();
      return false;
    }
  }

  void ShowSaveRows() const {
    const auto span = fable2_ui_front_menu_save_span(base, ctx.r28.u32);
    ctx.r11.u64 = span.end;
    ctx.r10.u64 = span.first;
    ctx.r9.u64 = span.bytes;
    ctx.r11.s64 = span.count;
    const auto limit = fable2_ui_front_menu_save_limit(span.count);
    ctx.r10.u64 = limit.difference & static_cast<uint64_t>(limit.signed_mask);
    ctx.xer.ca = limit.carry;
    ctx.r8.s64 = limit.signed_mask;
    ctx.r29.u64 = limit.count;
    ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      Invocation call{*this, {}};
      fable2_ui_front_menu_visit_save_rows(base, ctx.r30.u32, ctx.r29.u32, &call, AppendSaveRow);
      if (call.failure) std::rethrow_exception(call.failure);
    }
  }

  void OfferMultipleSaves() const {
    ctx.r11.s64 = kDialogs;
    ctx.r29.u64 = Field(ctx.r30.u32, 20);
    DialogText(kDialogs - 20420, 96, false, 0x826C8A7C);
    ctx.r4.u64 = ctx.r29.u64;
    Call(sub_823F8C30, 0x826C8A84);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = Field(ctx.r30.u32, 20);
    Call(sub_823F9140, 0x826C8A90);
    const auto span = fable2_ui_front_menu_save_span(base, ctx.r28.u32);
    ctx.r10.u64 = span.end;
    ctx.r9.u64 = span.first;
    ctx.r8.u64 = span.bytes;
    ctx.xer.ca = span.carry;
    ctx.r11.s64 = span.count;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 2, ctx.xer);
    if (ctx.cr6.gt) ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    const uint32_t layout = fable2_ui_front_menu_save_layout(ctx.r11.u32);
    Store(ctx.r30.u32, 64, layout);
    RefreshSaveTemplates();
    ShowSaveRows();

    ctx.r11.s64 = kDialogs;
    ctx.r31.u64 = Field(ctx.r30.u32, 20);
    DialogText(kDialogs - 20416, 96, false, 0x826C8B9C);
    ctx.r4.u64 = ctx.r31.u64;
    Call(sub_823F8C30, 0x826C8BA4);
    ctx.r5.u64 = Field(ctx.r30.u32, 120);
    ctx.r4.u64 = Field(ctx.r30.u32, 20);
    Call(sub_823F8268, 0x826C8BB0);
    ctx.r9.u64 = Field(ctx.r30.u32, 64);
    ctx.r11.s64 = kDialogs - 20380;
    ctx.r10.u64 = uint32_t{ctx.r9.u32} * 4;
    ctx.r31.u64 = Field(ctx.r30.u32, 20);
    DialogText(kDialogs - 20380 + ctx.r10.u64, 96, false, 0x826C8BD0);
    ctx.r4.u64 = ctx.r31.u64;
    Call(sub_823F8C30, 0x826C8BD8);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = Field(ctx.r30.u32, 20);
    Call(sub_823F9140, 0x826C8BE4);
    ctx.r8.s64 = kMenu;
    ctx.r7.s64 = kDialogs;
    ctx.r6.u64 = 0;
    ctx.r5.u64 = ctx.r7.u64 - 30632;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = Field(ctx.r8.u32, 26788);
    Call(ProcessAndProcessAndProcess2485_82306098, 0x826C8C00);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndVcallAndClear3_822ADE08, 0x826C8C08);
    ctx.r6.u64 = 5;
    Store(ctx.r30.u32, 24, ctx.r6.u32);
    DropLocalized(84, 0x826C8C18);
  }

  void ContinueGame() const {
    if (!LoadSaveOptions()) {
      ShowContinueError(true);
      return;
    }
    const auto initial = fable2_ui_front_menu_save_span(base, ctx.r28.u32);
    ctx.r11.u64 = initial.end;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r10.u64 = initial.first;
    ctx.r9.u64 = initial.bytes;
    ctx.xer.ca = initial.carry;
    ctx.r8.s64 = initial.count;
    ctx.cr0.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ShowContinueError(false);
      return;
    }
    ShowSaveProgress();
    const auto loaded = fable2_ui_front_menu_save_span(base, ctx.r28.u32);
    ctx.r10.u64 = loaded.end;
    ctx.r9.u64 = loaded.first;
    ctx.r8.u64 = loaded.bytes;
    ctx.r7.u64 = static_cast<uint32_t>(loaded.bytes) & ~3u;
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 4, ctx.xer);
    if (ctx.cr6.eq) OfferSingleSave();
    else OfferMultipleSaves();
  }

  void OpenDownloadableContent() const {
    const auto mask = fable2_ui_front_menu_user_mask(base);
    ctx.r9.u64 = 1;
    ctx.r11.u64 = mask.index;
    ctx.r10.u64 = mask.enabled;
    ctx.r8.u64 = mask.flag;
    ctx.r7.u64 = mask.enabled & mask.flag;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!mask.matches) {
      const DialogPair unavailable{kHelp, kHelp, -16276, -32420,
                                   0x826C8D78, 0x826C8D9C, 0x826C8DC8,
                                   96, 84, 92, 88, true, true, false};
      ShowDialogPair(unavailable, ctx.r31, ctx.r29);
      ctx.r31.u64 = 0;
      fable2_ui_front_menu_reset_confirmation(base, ctx.r30.u32);
      return;
    }
    ctx.r11.s64 = kLocale;
    ctx.r6.s64 = -1;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = Field(ctx.r11.u32, static_cast<uint32_t>(-27352));
    Call(sub_82CBC618, 0x826C8D40);
    Call(sub_823684C0, 0x826C8D44);
    ctx.r10.u64 = Field(ctx.r30.u32, 0);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r9.u64 = Field(ctx.r10.u32, 28);
    Jump(ctx.r9.u32, 0x826C8D58);
  }

  void UpdateButtonLabel(int64_t name, bool visible, uint32_t resume) const {
    DialogText(name, 84, true, resume);
    ctx.r5.u64 = visible;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r6.u64 = Field(ctx.r30.u32, 20);
    ctx.r3.u64 = ctx.r30.u64;
    Call(sub_826CBA78, resume + 20);
    ctx.r3.u64 = ctx.r1.u64 + 84;
    Call(DestructRefCounted_82214F08, resume + 28);
  }

  void SetSubtitles(bool enabled) const {
    ctx.r11.u64 = Field(static_cast<uint32_t>(kMenu), 26920);
    ctx.r10.s64 = kMenu;
    ctx.r5.u64 = enabled;
    ctx.r4.u64 = Field(ctx.r10.u32, 26932);
    ctx.r9.u64 = Field(ctx.r11.u32, 12);
    ctx.r3.u64 = Field(ctx.r9.u32, 40);
    Call(sub_824E6E18, enabled ? 0x826C8E74 : 0x826C8F84);
    if (enabled) {
      ctx.r8.s64 = kText;
      UpdateButtonLabel(kText - 11340, false, 0x826C8E88);
      UpdateButtonLabel(ctx.r29.s64, true, 0x826C8EB4);
      ctx.r3.u64 = Field(ctx.r30.u32, 20);
      ctx.r7.u64 = Field(ctx.r3.u32, 0);
      ctx.r6.u64 = Field(ctx.r7.u32, 12);
      Jump(ctx.r6.u32, 0x826C8EE4);
      ctx.r5.u64 = Field(ctx.r3.u32, 0);
      ctx.r4.u64 = Field(ctx.r5.u32, 16);
      Jump(ctx.r4.u32, 0x826C8EF4);
      return;
    }
    UpdateButtonLabel(ctx.r29.s64, false, 0x826C8F94);
    UpdateButtonLabel(ctx.r31.s64, true, 0x826C8FC0);
    ctx.r3.u64 = Field(ctx.r30.u32, 20);
    ctx.r8.u64 = Field(ctx.r3.u32, 0);
    ctx.r7.u64 = Field(ctx.r8.u32, 12);
    Jump(ctx.r7.u32, 0x826C8FF0);
    ctx.r6.u64 = Field(ctx.r3.u32, 0);
    ctx.r5.u64 = Field(ctx.r6.u32, 16);
    Jump(ctx.r5.u32, 0x826C9000);
  }

  uint8_t ExecuteStep(EventStep step, const MenuAction* action) const {
    switch (step) {
      case EventStep::LocaleChanged: LocaleChanged(); break;
      case EventStep::OpenOverlay: DisplayConfirmation(true); break;
      case EventStep::CloseOverlay: DisplayConfirmation(false); break;
      case EventStep::BeginButton: BeginButton(); break;
      case EventStep::MatchButton: return MatchButton(*action);
      case EventStep::ActivateButton:
        switch (action->action) {
          case 0: StartNewGame(); break;
          case 1: ContinueGame(); break;
          case 2: OpenDownloadableContent(); break;
          case 3: SetSubtitles(true); break;
          case 4: SetSubtitles(false); break;
        }
        break;
    }
    return 1;
  }

  static uint8_t Dispatch(void* opaque, EventStep step, const MenuAction* action) noexcept {
    auto& call = *static_cast<Invocation*>(opaque);
    try {
      return call.handler.ExecuteStep(step, action);
    } catch (...) {
      call.failure = std::current_exception();
      return 2;
    }
  }

  void Handle() const {
    Enter(__savegprlr_23, 0x826C81A8, 240);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = Field(ctx.r31.u32, 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 302, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 141, ctx.xer);
      if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 140, ctx.xer);
    }
    Invocation call{*this, {}};
    fable2_ui_front_menu_event(ctx.r11.u32, &call, Dispatch);
    if (call.failure) std::rethrow_exception(call.failure);
    Leave(__restgprlr_23, 240);
  }
};

}  // namespace

extern "C" REX_FUNC(fable2_rust_handle_front_menu_event) {
  if (fable2::functrace::enabled()) {
    __imp__FrontMenu_HandleEvent(ctx, base);
    return;
  }
  FrontMenuEventCall{{ctx, base}}.Handle();
}

#endif
