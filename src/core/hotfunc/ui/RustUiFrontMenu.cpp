#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <bit>
#include <exception>

#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiFrontMenu.inc"
#undef UI_CALLEE
#undef UI_HOOK

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(ConstructAndIncrementCounter_82BFF710);
DECLARE_REX_FUNC(DestructAndSetDescriptor_82BFF750);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1802_82289530);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1881_82C0B7F8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1981_82BFC7F8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2060_82C0B288);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2194_82BFC810);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2195_82BFC8D0);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(sub_82BFF7D8);
DECLARE_REX_FUNC(sub_82BFF848);
DECLARE_REX_FUNC(sub_82BFFAA8);

namespace {

struct ElementDescriptor {
  uint32_t words[5];
  uint8_t traits[2];
};

struct ElementVariant {
  uint32_t option, toggle, style, fallback, toggle_raw, style_raw;
};

using CompareVariant = bool (*)(void*, uint32_t, uint32_t, uint32_t, bool);
using VisitVariant = bool (*)(void*, uint32_t, uint32_t);

struct MenuAccess {
  uint32_t frontend, index, enabled, flag, account, receiver;
};

struct MenuProgress {
  uint32_t ready;
  int32_t current;
  uint32_t saved;
  bool differed;
};

struct ButtonText {
  int64_t address, address_base;
  uint32_t resume;
  uint8_t slot, base_register, saved_register;
};

struct MenuButtonSpec {
  ButtonText labels[4];
  uint32_t spawn, localize;
  uint8_t temporary, last_label_register, detail_register, menu_id_register;
};

enum class MenuPopulationStep : uint8_t {
  CheckAccess, CheckExtraButton, AddButton, PrepareFormattedTitle, CheckProfiles, Finalize
};
using PopulateMenu = uint8_t (*)(void*, MenuPopulationStep, const MenuButtonSpec*);

extern "C" {
ElementDescriptor fable2_ui_front_menu_prepare_descriptor(uint8_t*, uint32_t, uint32_t);
void fable2_ui_front_menu_initialize_element(uint8_t*, uint32_t, uint32_t);
ElementVariant fable2_ui_front_menu_read_variant(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_front_menu_visit_variants(uint8_t*, uint32_t, uint32_t, void*, CompareVariant, VisitVariant);
MenuAccess fable2_ui_front_menu_access(uint8_t*);
MenuProgress fable2_ui_front_menu_progress(uint8_t*);
void fable2_ui_front_menu_populate(void*, PopulateMenu);
double fable2_ui_expand_float(uint32_t);
}

struct FrontMenuCall : fable2::ui::GuestFrame {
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
    const auto callee = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = callee.table;
    ctx.r10.u64 = callee.method;
    Jump(callee.method, resume);
  }

  struct FrontMenuInvocation {
    const FrontMenuCall& menu;
    std::exception_ptr failure;
  };

  PPCRegister& MenuRegister(uint8_t slot) const {
    static constexpr PPCRegister PPCContext::* registers[]{
        &PPCContext::r8, &PPCContext::r9, &PPCContext::r10, &PPCContext::r11,
        &PPCContext::r24, &PPCContext::r25, &PPCContext::r26, &PPCContext::r27,
        &PPCContext::r28, &PPCContext::r29, &PPCContext::r30,
    };
    return ctx.*registers[slot < 12 ? slot - 8 : slot - 20];
  }

  void MenuText(const ButtonText& text) const {
    if (text.base_register) MenuRegister(text.base_register).s64 = text.address_base;
    if (text.saved_register) MenuRegister(text.saved_register).s64 = text.address;
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + text.slot;
    ctx.r4.s64 = text.address;
    Call(ConstructRefCounted_8222CF18, text.resume);
  }

  void CheckMenuAccess() const {
    const auto access = fable2_ui_front_menu_access(base);
    ctx.r11.u64 = access.frontend;
    ctx.r10.u64 = access.enabled;
    ctx.r9.s64 = -2092367872;
    ctx.r8.u64 = 1;
    ctx.r29.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = access.index;
    ctx.r30.u64 = 0;
    ctx.r7.u64 = access.flag;
    ctx.r6.u64 = access.account;
    ctx.r5.u64 = access.flag & access.enabled;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    ctx.r3.u64 = access.receiver;
    if (!ctx.cr6.eq) {
      Call(sub_824E69E8, 0x826CA730);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      ctx.r30.u64 = !ctx.cr6.eq;
    }
  }

  void PrepareFormattedTitle() const {
    MenuText({-2113077248 - 11168, -2113077248, 0x826CA8BC, 112, 11, 0});
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess1726_82301D40, 0x826CA8C8);

    const auto progress = fable2_ui_front_menu_progress(base);
    ctx.r10.s64 = -2093875200;
    ctx.r11.u64 = ctx.r29.u64;
    ctx.r9.u64 = progress.ready;
    ctx.cr6.compare<uint32_t>(progress.ready, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = static_cast<uint32_t>(progress.current);
      ctx.cr6.compare<int32_t>(progress.current, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.u64 = progress.saved;
        ctx.r10.u64 -= ctx.r11.u64;
        ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
        ctx.r8.u64 = ctx.r10.u32 == 0;
        ctx.r11.u64 = progress.differed;
      }
    }
    ctx.r11.u64 = ctx.r11.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2113208320;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      ctx.r4.u64 = ctx.r11.u64 - 3440;
      Call(ProcessAndProcessAndProcess2465_82B38F30, 0x826CA920);
    }
  }

  bool CheckProfiles() const {
    ctx.r9.s64 = -2093875200;
    ctx.r11.s64 = -2113077248;
    ctx.r8.u64 = ctx.r9.u64 - 26692;
    ctx.r30.u64 = ctx.r11.u64 - 11100;
    ctx.r11.u64 = Field(ctx.r8.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 1, ctx.xer);
    return ctx.cr6.gt;
  }

  void AddMenuButton(const MenuButtonSpec& button) const {
    for (unsigned index = 0; index < 3; ++index) {
      MenuText(button.labels[index]);
    }
    if (button.localize) {
      MenuRegister(button.last_label_register).u64 = ctx.r1.u64 + button.labels[0].slot;
      MenuRegister(button.detail_register).u64 = ctx.r1.u64 + button.labels[1].slot;
      MenuRegister(button.menu_id_register).u64 = Field(ctx.r31.u32, 20);
      MenuText(button.labels[3]);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r1.u64 + button.temporary;
      Call(ProcessAndProcessAndProcess1726_82301D40, button.localize);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r6.u64 = MenuRegister(button.detail_register).u64;
      ctx.r7.u64 = MenuRegister(button.last_label_register).u64;
      ctx.r10.u64 = MenuRegister(button.menu_id_register).u64;
    } else {
      ctx.r5.u64 = ctx.r1.u64 + button.temporary;
      ctx.r6.u64 = ctx.r1.u64 + button.labels[1].slot;
      ctx.r7.u64 = ctx.r1.u64 + button.labels[0].slot;
      ctx.r10.u64 = Field(ctx.r31.u32, 20);
    }
    Store(ctx.r1.u32, 84, ctx.r29.u32);
    ctx.r8.u64 = 0;
    ctx.r9.u64 = 2;
    ctx.r4.u64 = ctx.r1.u64 + button.labels[2].slot;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ExpandableMenu_SpawnButton, button.spawn);

    uint32_t resume = button.spawn + 8;
    if (button.localize) {
      ctx.r3.u64 = ctx.r1.u64 + button.temporary;
      Call(ReleaseGlobalRef_821C6868, resume);
      resume += 8;
    }
    for (int index = 2; index >= 0; --index, resume += 8) {
      ctx.r3.u64 = ctx.r1.u64 + button.labels[index].slot;
      Call(DestructRefCounted_82214F08, resume);
    }
  }

  void FinalizePopulation() const {
    Call(sub_82373650, 0x826CAC64);
    ctx.r7.u64 = ctx.r3.u8;
    ctx.r5.s64 = -1;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r1.u64 + 108;
    ctx.r4.u64 = ctx.cr6.eq ? ctx.r30.u64 : ctx.r28.u64;
    Call(ConstructRefCounted_8222CF18, 0x826CAC84);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r1.u64 + 108;
    ctx.r6.u64 = Field(ctx.r31.u32, 20);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_826CBA78, 0x826CAC98);
    ctx.r3.u64 = ctx.r1.u64 + 108;
    Call(DestructRefCounted_82214F08, 0x826CACA0);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ReleaseGlobalRef_821C6868, 0x826CACA8);
  }

  uint8_t PopulationStep(MenuPopulationStep step, const MenuButtonSpec* button) const {
    switch (step) {
      case MenuPopulationStep::CheckAccess:
        CheckMenuAccess();
        break;
      case MenuPopulationStep::CheckExtraButton:
        ctx.r8.u64 = ctx.r30.u8;
        ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
        return !ctx.cr6.eq;
      case MenuPopulationStep::AddButton:
        AddMenuButton(*button);
        break;
      case MenuPopulationStep::PrepareFormattedTitle:
        PrepareFormattedTitle();
        break;
      case MenuPopulationStep::CheckProfiles:
        return CheckProfiles();
      case MenuPopulationStep::Finalize:
        FinalizePopulation();
        break;
    }
    return 1;
  }

  static uint8_t DispatchPopulation(void* opaque, MenuPopulationStep step,
                                    const MenuButtonSpec* button) noexcept {
    auto& visit = *static_cast<FrontMenuInvocation*>(opaque);
    try {
      return visit.menu.PopulationStep(step, button);
    } catch (...) {
      visit.failure = std::current_exception();
      return 2;
    }
  }

  void Populate() const {
    Enter(__savegprlr_24, 0x826CA6E8, 192);
    FrontMenuInvocation visit{*this, {}};
    fable2_ui_front_menu_populate(&visit, DispatchPopulation);
    if (visit.failure) std::rethrow_exception(visit.failure);
    Leave(__restgprlr_24, 192);
  }

  void ReportMissingElement() const {
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ConstructAndIncrementCounter_82BFF710, 0x82C217EC);
    ctx.r11.s64 = -2113863680;
    ctx.r10.s64 = -2113273856;
    ctx.r4.u64 = ctx.r11.u64 - 18820;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r31.u64 = ctx.r10.u64 + 31240;
    Call(sub_82BFF7D8, 0x82C21804);
    ctx.r4.u64 = ctx.r23.u64;
    Call(sub_82BFF848, 0x82C2180C);
    ctx.r4.u64 = ctx.r31.u64;
    Call(sub_82BFF7D8, 0x82C21814);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r31.u64 = Field(ctx.r27.u32, 0);
    Call(sub_82BFFAA8, 0x82C21820);
    ctx.r9.s64 = -2113863680;
    ctx.r8.u64 = Field(ctx.r31.u32, 8);
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r9.u64 - 18928;
    ctx.r5.u64 = 647;
    ctx.r3.u64 = ctx.r27.u64;
    Jump(ctx.r8.u32, 0x82C21840);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(DestructAndSetDescriptor_82BFF750, 0x82C21848);
  }

  bool LoadElementDescription() const {
    ctx.r11.u64 = Field(ctx.r27.u32, 0);
    ctx.r10.s64 = -2093809664;
    ctx.r3.u64 = ctx.r27.u64;
    ctx.r4.u64 = ctx.r10.u64 + 19784;
    ctx.r9.u64 = Field(ctx.r11.u32, 4);
    Jump(ctx.r9.u32, 0x82C21870);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;

    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r27.u64;
    const auto descriptor = fable2_ui_front_menu_prepare_descriptor(base, ctx.r31.u32, ctx.r4.u32);
    ctx.r11.u64 = descriptor.words[0];
    ctx.r10.u64 = descriptor.words[1];
    ctx.r9.u64 = descriptor.words[2];
    ctx.r8.u64 = descriptor.words[3];
    ctx.r7.u64 = descriptor.words[4];
    ctx.r6.u64 = descriptor.traits[0];
    ctx.r5.u64 = descriptor.traits[1];
    Call(ProcessAndProcessAndProcess2196_82C4F8A8, 0x82C218C0);
    ctx.r4.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void AllocateElement() const {
    ctx.r3.u64 = 32;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C218D4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r24.u64 = 0;
    ctx.r25.u64 = ctx.r3.u32 == 0 ? 0 : ctx.r3.u64;
    if (ctx.cr6.eq) return;
    ctx.r11.s64 = -2113929216;
    ctx.r10.u64 = ctx.r1.u64 + 80;
    ctx.r9.u64 = ctx.r1.u64 + 84;
    ctx.r8.u64 = ctx.r1.u64 + 88;
    ctx.r7.u64 = ctx.r1.u64 + 80;
    ctx.fpscr.disableFlushMode();
    const uint32_t initial = Field(ctx.r11.u32, 3084);
    ctx.f0.f64 = fable2_ui_expand_float(initial);
    ctx.r6.s64 = -2113863680;
    // Retain the guest single-precision payload in the vector lanes even
    // though the scalar load also widens it for the floating-point register.
    Store(ctx.r1.u32, 84, initial);
    ctx.r5.u64 = 16;
    Store(ctx.r1.u32, 88, initial);
    ctx.r4.u64 = ctx.r6.u64 - 19080;
    Store(ctx.r1.u32, 80, initial);

    const auto load = [this](uint32_t address) {
      return simde_mm_shuffle_epi8(
          simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(REX_RAW_ADDR(address & ~0xFu))),
          simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(&VectorMaskL[(address & 0xF) * 16])));
    };
    auto v63 = load(ctx.r10.u32);
    fable2_ui_front_menu_initialize_element(base, ctx.r25.u32, ctx.r4.u32);
    Store(ctx.r1.u32, 80, initial);
    const auto v62 = load(ctx.r9.u32);
    auto v61 = load(ctx.r8.u32);
    const auto v60 = load(ctx.r7.u32);
    v61 = simde_mm_castps_si128(simde_mm_blend_ps(
        simde_mm_castsi128_ps(v61), simde_mm_permute_ps(simde_mm_castsi128_ps(v62), 57), 4));
    v63 = simde_mm_castps_si128(simde_mm_blend_ps(
        simde_mm_castsi128_ps(v63), simde_mm_permute_ps(simde_mm_castsi128_ps(v60), 57), 4));
    v61 = simde_mm_castps_si128(simde_mm_blend_ps(
        simde_mm_castsi128_ps(v61), simde_mm_permute_ps(simde_mm_castsi128_ps(v63), 78), 3));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v60.u8), v60);
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v61.u8), v61);
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v62.u8), v62);
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v63.u8), v63);
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(REX_RAW_ADDR((ctx.r25.u32 + 16) & ~0xFu)),
                        simde_mm_shuffle_epi8(v61, simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(VectorMaskL))));
  }

  void LoadElementVariant(uint32_t record) const {
    const auto variant = fable2_ui_front_menu_read_variant(base, record, ctx.r26.u32);
    ctx.r3.u64 = ctx.r1.u64 + 144;
    ctx.r5.u64 = variant.option;
    ctx.r4.u64 = variant.fallback;
    Call(ProcessAndProcessAndProcess1981_82BFC7F8, 0x82C21998);
    ctx.r4.u64 = variant.toggle;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    ctx.cr6.compare<int32_t>(static_cast<int32_t>(variant.toggle_raw), -1, ctx.xer);
    Call(ProcessAndProcessAndProcess2195_82BFC8D0, 0x82C219B0);
    ctx.r4.u64 = variant.style;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    ctx.cr6.compare<uint32_t>(variant.style_raw, 0, ctx.xer);
    Call(ProcessAndProcessAndProcess2194_82BFC810, 0x82C219C8);
    ctx.r5.u64 = ctx.r1.u64 + 144;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Invoke(ctx.r27.u32, 12, 0x82C219E4);
    ctx.r9.u64 = Field(ctx.r1.u32, 96);
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 96;
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(ProcessAndProcessAndProcess1881_82C0B7F8, 0x82C219FC);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = ctx.r25.u64;
      ctx.r6.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess2510_82C216A8, 0x82C21A10);
    }
    ctx.r3.u64 = Field(ctx.r1.u32, 100);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 4, 0x82C21A2C);
    Store(ctx.r1.u32, 100, 0);
    Store(ctx.r1.u32, 96, 0);
  }

  static bool VisitElementVariant(void* opaque, uint32_t records, uint32_t record,
                                  uint32_t key, bool matches) noexcept {
    auto& visit = *static_cast<FrontMenuInvocation*>(opaque);
    auto& regs = visit.menu.ctx;
    regs.r11.u64 = records;
    regs.r31.u64 = record;
    regs.r10.u64 = key;
    regs.cr6.compare<uint32_t>(key, regs.r23.u32, regs.xer);
    if (!matches) return true;
    try {
      visit.menu.LoadElementVariant(record);
      return true;
    } catch (...) {
      visit.failure = std::current_exception();
      return false;
    }
  }

  static bool NextElementVariant(void* opaque, uint32_t index, uint32_t length) noexcept {
    auto& regs = static_cast<FrontMenuInvocation*>(opaque)->menu.ctx;
    regs.r11.u64 = length;
    regs.r29.u64 = index;
    regs.r30.u64 = uint64_t{index} * 4;
    regs.cr6.compare<uint32_t>(index, length, regs.xer);
    return true;
  }

  void EnsureElement() const {
    Enter(__savegprlr_23, 0x82C217C0, 304);
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r23.u64 = Field(ctx.r26.u32, 16);
    ctx.r5.u64 = ctx.r23.u64;
    Call(ProcessBinarySearch_82C21458, 0x82C217D8);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ReportMissingElement();
      ctx.r3.u64 = 0;
      Leave(__restgprlr_23, 304);
      return;
    }
    if (!LoadElementDescription()) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_23, 304);
      return;
    }
    AllocateElement();
    ctx.r11.u64 = Field(ctx.r26.u32, 32);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    Store(ctx.r25.u32, 12, ctx.r11.u32);
    Call(ProcessAndProcessAndProcess2060_82C0B288, 0x82C21960);
    ctx.r10.u64 = Field(ctx.r28.u32, 12);
    ctx.r29.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r30.u64 = 0;
      FrontMenuInvocation visit{*this, {}};
      fable2_ui_front_menu_visit_variants(
          base, ctx.r28.u32, ctx.r23.u32, &visit, VisitElementVariant, NextElementVariant);
      if (visit.failure) std::rethrow_exception(visit.failure);
    }

    ctx.r5.u64 = ctx.r25.u64;
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r27.u64;
    Call(ProcessAndProcessAndProcess2197_82C4FA78, 0x82C21A58);
    ctx.r3.u64 = ctx.r1.u64 + 144;
    Call(ProcessAndProcessAndProcess1802_82289530, 0x82C21A60);
    ctx.r3.u64 = ctx.r25.u64;
    Leave(__restgprlr_23, 304);
  }
};

}  // namespace

extern "C" REX_FUNC(fable2_rust_populate_front_menu) {
  if (fable2::functrace::enabled()) {
    __imp__FrontMenu_Populate(ctx, base);
    return;
  }
  FrontMenuCall{{ctx, base}}.Populate();
}

extern "C" REX_FUNC(fable2_rust_ensure_front_menu_element) {
  if (fable2::functrace::enabled()) {
    __imp__FrontMenu_EnsureElement(ctx, base);
    return;
  }
  FrontMenuCall{{ctx, base}}.EnsureElement();
}

#endif
