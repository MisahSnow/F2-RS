#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextOrder.inc"
#undef UI_ENTRY
#undef UI_HOOK
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(FindChainRoot5_824708F8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2380_82C092E0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2381_82C09368);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2378_82BFC6A8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1917_82C08778);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(sub_82C091B0);

namespace {

constexpr int64_t kState = -2093809664;
constexpr int64_t kPreviousGroupTable = -2101280768 - 23952;
constexpr int64_t kNextGroupTable = -2101280768 - 23816;

struct InsertionPoint {
  uint32_t parent, leaf, query, key, order;
  bool searched, read_order, carry, goes_left;
};
struct Predecessor { uint32_t query_key, node_key, order; bool read_order, carry; };
struct Inserted { uint32_t owner, node; };
struct KeyRange { uint64_t first, last; uint8_t flag; };
struct GroupSlot { uint32_t offset, label; };
struct GroupBudget { uint32_t previous, weight; uint64_t current; };
struct ManagerPool { int64_t width, allocation; uint64_t sum; uint32_t first, second, multiplier; };
struct AllocationBudget {
  uint64_t available, balance, borrow_count;
  uint32_t reserved, used;
  bool allowed, borrow;
};
struct RecoveryPlan {
  uint32_t head, node, element, key_or_weight;
  uint64_t accumulated;
  bool sentinel, enough;
};
struct GroupSelection { uint32_t group; uint8_t active, desired, flagged; };
struct UnlinkResult { uint32_t owner, previous, next; };

extern "C" {
InsertionPoint fable2_ui_text_order_parent(uint8_t*, uint32_t, uint32_t, uint32_t);
Predecessor fable2_ui_text_order_predecessor(uint8_t*, uint32_t, uint32_t);
Inserted fable2_ui_text_order_record_insert(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_order_record_existing(uint8_t*, uint32_t, uint32_t);
KeyRange fable2_ui_text_order_key_range(uint8_t*, uint32_t, uint32_t);
GroupSlot fable2_ui_text_order_group_slot(uint8_t*, uint32_t, bool);
GroupBudget fable2_ui_text_order_change_group_budget(uint8_t*, uint32_t, uint32_t, bool);
void fable2_ui_text_order_set_group(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_order_init_manager(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ManagerPool fable2_ui_text_order_manager_pool(uint8_t*, uint32_t, uint32_t);
AllocationBudget fable2_ui_text_order_take_budget(uint8_t*, uint32_t, uint64_t);
RecoveryPlan fable2_ui_text_order_recover(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
GroupSelection fable2_ui_text_order_selection(uint8_t*, uint32_t, uint8_t);
UnlinkResult fable2_ui_unlink_node(uint8_t*, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_text_buffer_count(uint8_t*, uint32_t, bool);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
}

struct TextOrderCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t address, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, address, offset);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void CommitInsert(uint32_t resume, bool first) const {
    ctx.r7.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.u64 = first ? 1 : ctx.r31.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndProcessAndProcess2070_82C7E138, resume);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r29.u64;
    const auto inserted = fable2_ui_text_order_record_insert(base, ctx.r29.u32, ctx.r11.u32);
    ctx.r10.u64 = inserted.owner;
    ctx.r9.u64 = inserted.node;
  }

  void Insert() const {
    Enter(__savegprlr_26, 0x82C09FF0, 144);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r26.u64 = 1;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r5.u64;
    const auto point = fable2_ui_text_order_parent(base, ctx.r28.u32, ctx.r27.u32, ctx.r1.u32 + 80);
    ctx.r30.u64 = point.parent;
    ctx.r8.u64 = point.leaf;
    ctx.r31.u64 = point.goes_left;
    if (point.searched) {
      ctx.r6.u64 = point.query;
      ctx.r7.u64 = point.key;
      ctx.r10.u64 = point.carry ? 0 : UINT64_MAX;
      ctx.xer.ca = point.carry;
      if (point.read_order) ctx.r9.u64 = point.order;
    }
    ctx.r11.u64 = ctx.r31.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r28.u32, 4);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r10.u64 = Field(ctx.r11.u32, 0);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.eq) {
        CommitInsert(0x82C0A0C8, true);
        Leave(__restgprlr_26, 144);
        return;
      }
      Call(FindChainRoot5_824708F8, 0x82C0A0F0);
    }
    const auto relation = fable2_ui_text_order_predecessor(base, Field(ctx.r1.u32, 84), ctx.r27.u32);
    ctx.r9.u64 = relation.query_key;
    ctx.r8.u64 = relation.node_key;
    if (relation.read_order) ctx.r7.u64 = relation.order;
    ctx.xer.ca = relation.carry;
    ctx.r10.u64 = relation.carry ? 0 : UINT64_MAX;
    ctx.r11.u64 = ctx.r10.u32 & 1;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      CommitInsert(0x82C0A160, false);
    } else {
      ctx.r11.u64 = fable2_ui_text_order_record_existing(base, ctx.r29.u32, ctx.r1.u32 + 80);
      ctx.r10.u64 = 0;
      ctx.r3.u64 = ctx.r29.u64;
    }
    Leave(__restgprlr_26, 144);
  }

  void EraseKey() const {
    Enter(__savegprlr_29, 0x82C0A1A8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Call(ProcessAndProcessAndProcess2381_82C09368, 0x82C0A1B8);
    REX_STORE_U32(ctx.r1.u32 + 92, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r4.u64 = ctx.r30.u64;
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess2380_82C092E0, 0x82C0A1D8);
    REX_STORE_U32(ctx.r1.u32 + 100, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    const auto range = fable2_ui_text_order_key_range(base, ctx.r1.u32, ctx.r31.u32);
    ctx.r11.u64 = 0;
    ctx.r30.u64 = range.last;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r29.u64 = range.first;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r6.u64 = range.flag;
    Call(ProcessAndProcessAndProcess2415_82C7DC58, 0x82C0A210);
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess2378_82BFC6A8, 0x82C0A224);
    ctx.r3.u64 = Field(ctx.r1.u32, 88);
    Leave(__restgprlr_29, 144);
  }

  uint32_t LookupGroup(bool destination) const {
    ctx.r12.s64 = destination ? kNextGroupTable : kPreviousGroupTable;
    const auto slot = fable2_ui_text_order_group_slot(base, ctx.r11.u32, destination);
    ctx.r0.u64 = slot.label;
    ctx.ctr.u64 = slot.label;
    return slot.offset;
  }

  void UpdateGroupBudget(bool add) const {
    ctx.xer.ca = ctx.r31.u32 > UINT32_MAX - 56;
    ctx.r11.u64 = ctx.r31.u64 + 56;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      const auto budget = fable2_ui_text_order_change_group_budget(base, ctx.r31.u32, ctx.r29.u32, add);
      if (add) {
        ctx.r9.u64 = budget.previous;
        ctx.r10.u64 = budget.current;
      } else {
        ctx.r10.u64 = budget.previous;
        ctx.r9.u64 = budget.weight;
        ctx.r8.u64 = budget.current;
      }
    }
  }

  void SelectGroup() const {
    Enter(__savegprlr_28, 0x82C0A238, 144);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = ctx.r30.u64 - 1;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 3, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r3.u64 = ctx.r31.u64 + LookupGroup(false);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        REX_STORE_U32(ctx.r1.u32 + 80, ctx.r29.u32);
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndProcessAndProcess2385_82C0A1A0, 0x82C0A2B0);
      }
    }
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 3, ctx.xer);
    if (ctx.cr6.eq) UpdateGroupBudget(false);
    ctx.r11.u64 = ctx.r28.u64 - 1;
    fable2_ui_text_order_set_group(base, ctx.r29.u32, ctx.r28.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 3, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r31.u64 + LookupGroup(true);
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        REX_STORE_U32(ctx.r1.u32 + 80, ctx.r29.u32);
        ctx.r5.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r1.u64 + 88;
        Call(ProcessAndProcessAndProcess2068_82C09FE8, 0x82C0A33C);
      }
    }
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 3, ctx.xer);
    if (ctx.cr6.eq) UpdateGroupBudget(true);
    Leave(__restgprlr_28, 144);
  }

  void InitializeManager() const {
    Enter(__savegprlr_27, 0x82C0A428, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    Call(ConstructNode20_82A12B08, 0x82C0A440);
    ctx.r3.u64 = ctx.r31.u64 + 12;
    Call(ConstructNode20_82A12B08, 0x82C0A448);
    ctx.r3.u64 = ctx.r31.u64 + 24;
    Call(ConstructNode20_82A12B08, 0x82C0A450);
    ctx.r3.u64 = ctx.r31.u64 + 36;
    Call(ConstructNode20_82A12B08, 0x82C0A458);
    ctx.r30.u64 = 0;
    fable2_ui_text_order_init_manager(base, ctx.r31.u32, ctx.r29.u32, ctx.r28.u32, ctx.r27.u32);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C0A480);
    const auto pool = fable2_ui_text_order_manager_pool(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r3.u64 = 28;
    ctx.r9.u64 = pool.multiplier;
    ctx.r8.s64 = pool.width;
    ctx.r10.u64 = pool.second;
    ctx.r11.u64 = pool.first;
    ctx.r7.u64 = pool.sum;
    ctx.r29.s64 = pool.allocation;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0A4AC);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r7.u64 = 0;
      ctx.r5.u64 = Field(ctx.r31.u32, 52);
      ctx.r6.u64 = 1;
      ctx.r4.u64 = ctx.r29.u64;
      Call(sub_82C091B0, 0x82C0A4C8);
      ctx.r11.u64 = ctx.r3.u64;
      REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
    } else {
      REX_STORE_U32(ctx.r31.u32 + 48, ctx.r30.u32);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_27, 128);
  }

  void AllocateSlots() const {
    Enter(__savegprlr_29, 0x82C0A4F8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    const auto budget = fable2_ui_text_order_take_budget(base, ctx.r31.u32, ctx.r4.u64);
    ctx.r10.u64 = budget.used;
    ctx.r11.u64 = budget.reserved;
    ctx.r9.u64 = budget.available;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r4.u32, ctx.xer);
    if (budget.allowed) {
      ctx.r11.u64 = budget.balance;
      if (budget.borrow) {
        ctx.r9.u64 = 0;
        ctx.cr0.compare<int32_t>(static_cast<int32_t>(budget.borrow_count), 0, ctx.xer);
      }
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r30.u64 = ctx.r4.u64;
        do {
          ctx.r3.u64 = Field(ctx.r31.u32, 48);
          Call(ProcessAndProcessAndProcess1917_82C08778, 0x82C0A564);
          REX_STORE_U32(ctx.r1.u32 + 80, ctx.r3.u32);
          ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r4.u64 = ctx.r1.u64 + 80;
            ctx.r3.u64 = ctx.r29.u64;
            Call(ProcessAndStoreAndProcess2_82C6E430, 0x82C0A57C);
          }
          ctx.xer.ca = ctx.r30.u32 > 0;
          --ctx.r30.u64;
          ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
        } while (!ctx.cr0.eq);
      }
    }
    ctx.r3.u64 = budget.allowed;
    Leave(__restgprlr_29, 128);
  }

  void ClearElement() const {
    Enter(__savegprlr_27, 0x82C0A598, 128);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r3.u64 = Field(ctx.r27.u32, 16);
    Invoke(48, 0x82C0A5B4);
    ctx.r28.u64 = ctx.r27.u64 + 32;
    ctx.r31.u64 = Field(ctx.r27.u32, 32);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r29.u64 = 0;
      do {
        const auto unlink = fable2_ui_unlink_node(base, ctx.r28.u32, ctx.r31.u32, 0);
        if (unlink.owner == ctx.r28.u32) ctx.r10.u64 = unlink.previous;
        ctx.r3.u64 = Field(ctx.r31.u32, 16);
        ctx.r30.u64 = ctx.r31.u64 + 12;
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) Invoke(4, 0x82C0A64C);
        fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
        ctx.r3.u64 = ctx.r31.u64;
        Call(Free_Thunk_824FE010, 0x82C0A65C);
        ctx.r11.u64 = fable2_ui_text_buffer_count(base, ctx.r27.u32, false);
        ctx.r31.u64 = Field(ctx.r28.u32, 0);
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    ctx.r5.u64 = Field(ctx.r27.u32, 152);
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kState;
      ctx.r6.u64 = 4;
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r3.u64 = Field(ctx.r11.u32, 19756);
      Call(UITextElement_FieldByIndex, 0x82C0A694);
    }
    Leave(__restgprlr_27, 128);
  }

  void RecoverSlots() const {
    EnterInline(112, true);
    ctx.r11.u64 = ctx.r4.u64;
    ctx.r10.u64 = Field(ctx.r3.u32, 68);
    ctx.r4.u64 = ctx.r6.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r5.u64 = ctx.r7.u64;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r4.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      Call(ProcessAndProcessAndProcess2291_82C0A4F0, 0x82C0A85C);
    } else {
      ctx.r10.u64 = Field(ctx.r3.u32, 8);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      bool possible = false;
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = Field(ctx.r3.u32, 72);
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
        possible = !ctx.cr6.gt;
      }
      if (possible) {
        ctx.r6.u64 = ctx.r11.u8;
        const auto plan = fable2_ui_text_order_recover(base, ctx.r3.u32, ctx.r30.u32, ctx.r4.u32, ctx.r6.u32 != 0);
        ctx.r8.u64 = plan.head;
        ctx.r31.u64 = plan.node;
        ctx.r9.u64 = plan.element;
        if (plan.sentinel) {
          ctx.r10.u64 = 0;
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r8.u32, ctx.xer);
          ppc_trap(ctx, base, 22);
        }
        ctx.r11.u64 = plan.key_or_weight;
        ctx.r10.u64 = plan.accumulated;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r4.u32, ctx.xer);
        if (plan.enough) Call(ProcessAndProcessAndProcess2291_82C0A4F0, plan.sentinel ? 0x82C0A85C : 0x82C0A8F4);
        else ctx.r3.u64 = 0;
      } else {
        ctx.r3.u64 = 0;
      }
    }
    LeaveInline(112, true);
  }

  void ChangeSelection() const {
    Enter(__savegprlr_28, 0x82C0A990, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    const auto selection = fable2_ui_text_order_selection(base, ctx.r31.u32, ctx.r29.u8);
    ctx.r11.u64 = selection.flagged;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.u64 = selection.group;
      ctx.r10.u64 = selection.active;
      ctx.r11.u64 = selection.desired;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
      if (!ctx.cr6.eq) ApplySelection();
    }
    Leave(__restgprlr_28, 128);
  }

  void ApplySelection() const {
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r30.s64 = kState;
      ctx.r6.u64 = Field(ctx.r31.u32, 136);
      ctx.r7.u64 = ctx.r31.u64 + 40;
      ctx.r5.u64 = Field(ctx.r31.u32, 140);
      ctx.r4.u64 = 0;
      ctx.r3.u64 = Field(ctx.r30.u32, 19756);
      Call(ProcessAndProcessAndProcess2292_82C0A828, 0x82C0A9FC);
      ctx.r11.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return;
      ctx.r5.u64 = Field(ctx.r31.u32, 152);
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 2, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = Field(ctx.r30.u32, 19756);
        ctx.r6.u64 = 2;
        ctx.r4.u64 = ctx.r31.u64;
        Call(UITextElement_FieldByIndex, 0x82C0AA3C);
      }
    } else {
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 3, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kState;
        ctx.r6.u64 = 3;
        ctx.r3.u64 = Field(ctx.r11.u32, 19756);
        ctx.r4.u64 = ctx.r31.u64;
        Call(UITextElement_FieldByIndex, 0x82C0AA3C);
      }
    }
    ctx.r3.u64 = Field(ctx.r31.u32, 16);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r29.u64;
    Invoke(32, 0x82C0AA58);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)       \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                   \
      return;                                      \
    }                                              \
    TextOrderCall{{ctx, base}}.operation();         \
  }
#define UI_HOOK(address, symbol, replacement)
#define UI_CALLEE(symbol, role)
#include "RustUiTextOrder.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_select_text_group) {
  if (fable2::functrace::enabled()) {
    __imp__UITextElement_FieldByIndex(ctx, base);
    return;
  }
  TextOrderCall{{ctx, base}}.SelectGroup();
}

#endif
