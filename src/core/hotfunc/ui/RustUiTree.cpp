#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTree.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(CopyAssign_RefCounted_821F0108);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(sub_82C48700);
DECLARE_REX_FUNC(List_SpliceNode_827C6448);
DECLARE_REX_FUNC(sub_827C64C0);
DECLARE_REX_FUNC(List_SpliceNode4_82C239D0);
DECLARE_REX_FUNC(ProcessAndUpdateLinkedList_82C23A48);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(sub_82BFBD20);
DECLARE_REX_FUNC(sub_82BFD180);
DECLARE_REX_FUNC(sub_82C046F8);
DECLARE_REX_FUNC(sub_82C047A0);
DECLARE_REX_FUNC(sub_82C04E50);
DECLARE_REX_FUNC(sub_82C04EA8);
DECLARE_REX_FUNC(sub_82C04F00);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(Allocate_Thunk_8217DD10);

namespace {

struct IteratorMove {
  uint32_t bound;
  uint32_t cursor;
  uint32_t scratch_link;
  uint32_t compared_left;
  uint32_t compared_right;
  uint32_t traps;
  bool evaluated_scratch_link;
};

struct TreeExtent {
  uint32_t sentinel;
  uint32_t first_in_tree;
  uint32_t first_owner;
  uint32_t first;
  uint32_t last_owner;
  uint32_t last;
  bool whole_tree;
};

struct CursorRange {
  uint32_t owner;
  uint32_t node;
  bool valid;
  bool exhausted;
};

struct EraseKeyBounds {
  uint64_t first;
  uint64_t last;
};

struct InsertSearch {
  uint32_t parent;
  uint32_t query;
  uint32_t tested_key;
  uint32_t sentinel;
  bool chose_left;
  bool searched;
};

struct InsertResult {
  uint32_t owner;
  uint32_t node;
};

struct FieldChange {
  uint32_t previous;
  uint64_t current;
};

struct TextNodeFields {
  double x;
  double y;
  uint32_t copied[7];
};

struct InsertBalance {
  uint32_t sentinel;
  uint8_t color_before;
  bool changed_scratch;
  uint32_t r4;
  uint32_t r6;
  uint32_t r7;
  uint32_t r8;
};

enum class HintPosition : uint8_t { BeforeFirst, AfterLast, BeforeNode, AfterNode, Search };

struct InsertHint {
  uint32_t head;
  uint32_t first;
  uint32_t key;
  uint32_t boundary;
  uint32_t parent;
  HintPosition position;
};

struct HintNeighbor {
  uint32_t key;
  uint32_t link;
  uint32_t nil;
  bool valid;
};

struct RegistryErase {
  uint32_t child;
  uint32_t parent;
  uint32_t r4;
  uint32_t r8;
  uint32_t r9;
  uint32_t r10;
  uint32_t r11;
  uint32_t compare_left;
  uint32_t compare_right;
  bool changed_r4;
  bool changed_r8;
  bool removed_black;
};

struct RegistryEraseResult {
  uint64_t cursor;
  uint32_t count;
};

struct RegisteredKey {
  uint64_t owner;
  uint32_t found;
  uint32_t head;
  uint32_t inspected;
  bool changed_inspected;
};

using InnerRotation = void (*)(void*, uint32_t, uint32_t, uint32_t, bool);

struct RegistryRotation {
  PPCContext& ctx;
  uint8_t* base;
  uint64_t owner;
  bool long_record;
  uint32_t left_resume;
  uint32_t right_resume;
};

extern "C" {
IteratorMove fable2_ui_move_iterator(uint8_t*, uint32_t, uint32_t, bool);
TreeExtent fable2_ui_tree_extent(uint8_t*, uint32_t, uint64_t, uint64_t);
CursorRange fable2_ui_cursor_range(uint8_t*, uint32_t, uint32_t, uint32_t);
EraseKeyBounds fable2_ui_erase_key_bounds(uint8_t*, uint32_t, uint32_t);
InsertSearch fable2_ui_find_insert_position(uint8_t*, uint32_t, uint32_t, uint32_t);
bool fable2_ui_accept_insert_position(uint32_t, uint32_t);
InsertResult fable2_ui_store_insert_result(uint8_t*, uint32_t, uint32_t);
InsertResult fable2_ui_store_cursor(uint8_t*, uint32_t, uint32_t);
FieldChange fable2_ui_change_counter(uint8_t*, int32_t);
TextNodeFields fable2_ui_initialize_text_tree_node(
    uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t);
InsertBalance fable2_ui_link_text_tree_node(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint32_t fable2_ui_blacken_text_tree_root(uint8_t*, uint32_t);
InsertBalance fable2_ui_link_registry_tree_node(
    uint8_t*, uint32_t, uint32_t, uint32_t, bool, uint32_t, InnerRotation, void*);
uint32_t fable2_ui_blacken_registry_tree_root(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_init_registry_node(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_initialize_key_tree_node(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
RegisteredKey fable2_ui_find_registered_key(uint8_t*, uint64_t, uint32_t, uint32_t);
void fable2_ui_finish_registry_node(uint8_t*, uint32_t, uint32_t, uint32_t);
InsertHint fable2_ui_classify_insert_hint(uint8_t*, uint32_t, uint32_t, uint32_t);
HintNeighbor fable2_ui_resolve_insert_hint(uint8_t*, uint32_t, uint32_t, uint32_t,
                                          uint32_t, uint32_t, bool);
RegistryErase fable2_ui_unlink_registry_tree_node(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
RegistryEraseResult fable2_ui_finish_registry_erase(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct UiTree {
  PPCContext& ctx;
  uint8_t* base;

  void Enter(PPCFunc* save, uint32_t resume, uint32_t size) const {
    ctx.r12.u64 = ctx.lr;
    ctx.lr = resume;
    save(ctx, base);
    const uint32_t frame = ctx.r1.u32 - size;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
  }

  void Leave(PPCFunc* restore, uint32_t size) const {
    ctx.r1.u64 += size;
    restore(ctx, base);
  }

  void Call(PPCFunc* body, uint32_t resume) const {
    ctx.lr = resume;
    body(ctx, base);
  }

  void AllocateTextNode() const {
    Enter(__savegprlr_27, 0x82C04850, 128);
    ctx.r3.u64 = 60;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r31.u64 = ctx.r7.u64;
    ctx.r27.u64 = ctx.r8.u64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C04870);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      const auto fields = fable2_ui_initialize_text_tree_node(
          base, ctx.r3.u32, ctx.r30.u32, ctx.r29.u32, ctx.r28.u32, ctx.r31.u32, ctx.r27.u8);
      ctx.f0.f64 = fields.x;
      ctx.f13.f64 = fields.y;
      ctx.r7.u64 = 0;
      ctx.r6.u64 = fields.copied[0];
      ctx.r5.u64 = fields.copied[1];
      ctx.r4.u64 = fields.copied[2];
      ctx.r11.u64 = fields.copied[3];
      ctx.r10.u64 = fields.copied[4];
      ctx.r9.u64 = fields.copied[5];
      ctx.r8.u64 = fields.copied[6];
    }
    Leave(__restgprlr_27, 128);
  }

  void ReportTreeError(uint32_t resume, uint32_t message) const {
    ctx.r11.s64 = -2113273856;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r11.u64 + message;
    Call(SetString_822F2020, resume);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    Call(sub_822F1EC0, resume + 12);
    Call(sub_822F1F00, resume + 16);
    ctx.r10.s64 = -2113273856;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    ctx.r9.u64 = ctx.r10.u64 + 5696;
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r9.u32);
    Call(sub_826C3FA8, resume + 36);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 104);
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 16, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
      Call(Free_Thunk_824FE010, resume + 56);
    }
    ctx.r11.u64 = 15;
    REX_STORE_U32(ctx.r1.u32 + 100, 0);
    REX_STORE_U8(ctx.r1.u32 + 84, 0);
    REX_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
  }

  void LinkTextNode() const {
    Enter(__savegprlr_25, 0x82C05D20, 224);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r11.u64 = 97583104;
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r9.u64 = ctx.r11.u64 | 29788;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
    ctx.r31.u64 = ctx.r6.u64;
    ctx.r30.u64 = ctx.r7.u64;
    ctx.r27.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ReportTreeError(0x82C05D60, 5552);
    }
    ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
    ctx.r8.u64 = 0;
    ctx.r7.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r4.u64;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r28.u64;
    Call(sub_82C04848, 0x82C05DC4);

    ctx.r26.u64 = ctx.r3.u64;
    const auto result = fable2_ui_link_text_tree_node(
        base, ctx.r28.u32, ctx.r26.u32, ctx.r31.u32, ctx.r29.u8 != 0);
    ctx.r9.u64 = result.color_before;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.r11.u64 = result.sentinel;
    if (result.changed_scratch) {
      ctx.r4.u64 = result.r4;
      ctx.r6.u64 = result.r6;
      ctx.r7.u64 = result.r7;
      ctx.r8.u64 = result.r8;
    }
    ctx.r3.u64 = ctx.r25.u64;
    REX_STORE_U32(ctx.r25.u32 + 4, ctx.r26.u32);
    REX_STORE_U32(ctx.r25.u32, ctx.r28.u32);
    ctx.r10.u64 = fable2_ui_blacken_text_tree_root(base, ctx.r11.u32);
    Leave(__restgprlr_25, 224);
  }

  static void RotateRegistryParent(void* guest, uint32_t parent, uint32_t uncle,
                                   uint32_t child, bool left) {
    const auto& rotation = *static_cast<RegistryRotation*>(guest);
    auto& regs = rotation.ctx;
    auto* base = rotation.base;
    regs.r3.u64 = rotation.owner;
    regs.r4.u64 = parent;
    regs.r9.u64 = REX_LOAD_U8(uncle + (rotation.long_record ? 24 : 20));
    regs.r10.u64 = uncle;
    regs.r11.u64 = child;
    regs.r31.u64 = parent;
    regs.cr6.compare<uint32_t>(child, child, regs.xer);
    PPCFunc* body = left
        ? (rotation.long_record ? List_SpliceNode_827C6448 : List_SpliceNode4_82C239D0)
        : (rotation.long_record ? sub_827C64C0 : ProcessAndUpdateLinkedList_82C23A48);
    UiTree{regs, rotation.base}.Call(body, left ? rotation.left_resume : rotation.right_resume);
  }

  void LinkRegistryNode(uint32_t entry, uint32_t nil) const {
    Enter(__savegprlr_24, entry + 8, 224);
    const bool long_record = nil == 25;
    auto& owner = long_record ? ctx.r26 : ctx.r27;
    auto& node = long_record ? ctx.r27 : ctx.r26;
    auto& source = long_record ? ctx.r30 : ctx.r29;
    auto& head = long_record ? ctx.r29 : ctx.r30;
    owner.u64 = ctx.r4.u64;
    ctx.r11.u64 = long_record ? 357892096 : 536805376;
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r9.u64 = ctx.r11.u64 | (long_record ? 21844 : 65534);
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r10.u64 = REX_LOAD_U32(owner.u32 + 8);
    ctx.r31.u64 = ctx.r6.u64;
    source.u64 = ctx.r7.u64;
    ctx.r25.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ReportTreeError(entry + 0x48, 5552);
    }
    ctx.r3.u64 = long_record ? 28 : 24;
    head.u64 = REX_LOAD_U32(owner.u32 + 4);
    Call(Allocate_OrDbgBreak_8221F388, entry + 0x9C);
    node.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(node.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = source.u64 + 4;
      ctx.r3.u64 = node.u64 + 16;
      ctx.r11.u64 = fable2_ui_init_registry_node(base, node.u32, ctx.r31.u32, head.u32, source.u32);
      Call(CopyAssign_RefCounted_821F0108, entry + 0xCC);
      fable2_ui_finish_registry_node(base, node.u32, source.u32, nil);
    }

    RegistryRotation rotation{ctx, base, owner.u64, long_record,
                              entry + (long_record ? 0x1C8u : 0x1C0u),
                              entry + (long_record ? 0x29Cu : 0x294u)};
    const auto result = fable2_ui_link_registry_tree_node(
        base, owner.u32, node.u32, ctx.r31.u32, ctx.r28.u8 != 0, nil,
        RotateRegistryParent, &rotation);
    ctx.r9.u64 = result.color_before;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.r11.u64 = result.sentinel;
    if (result.changed_scratch) {
      ctx.r4.u64 = result.r4;
      ctx.r6.u64 = result.r6;
      ctx.r7.u64 = result.r7;
      ctx.r8.u64 = result.r8;
    }
    ctx.r3.u64 = ctx.r24.u64;
    REX_STORE_U32(ctx.r24.u32 + 4, node.u32);
    REX_STORE_U32(ctx.r24.u32, owner.u32);
    ctx.r10.u64 = fable2_ui_blacken_registry_tree_root(base, result.sentinel, nil - 1);
    Leave(__restgprlr_24, 224);
  }

  void LinkKeyNode() const {
    Enter(__savegprlr_24, 0x82BFBE08, 224);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r11.u64 = 1073676288;
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r9.u64 = 0x3ffffffe;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
    ctx.r31.u64 = ctx.r6.u64;
    ctx.r29.u64 = ctx.r7.u64;
    ctx.r26.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ReportTreeError(0x82BFBE48, 5552);
    }
    ctx.r3.u64 = 20;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
    Call(Allocate_Thunk_8217DD10, 0x82BFBE9C);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r25.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_initialize_key_tree_node(
          base, ctx.r25.u32, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32);
    }
    const auto result = fable2_ui_link_registry_tree_node(
        base, ctx.r27.u32, ctx.r25.u32, ctx.r31.u32, ctx.r28.u8 != 0, 17, nullptr, nullptr);
    ctx.r9.u64 = result.color_before;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.r11.u64 = result.sentinel;
    if (result.changed_scratch) {
      ctx.r4.u64 = result.r4;
      ctx.r6.u64 = result.r6;
      ctx.r7.u64 = result.r7;
      ctx.r8.u64 = result.r8;
    }
    ctx.r3.u64 = ctx.r24.u64;
    REX_STORE_U32(ctx.r24.u32 + 4, ctx.r25.u32);
    REX_STORE_U32(ctx.r24.u32, ctx.r27.u32);
    ctx.r10.u64 = fable2_ui_blacken_registry_tree_root(base, result.sentinel, 16);
    Leave(__restgprlr_24, 224);
  }

  void ChangeRegistration(bool insert, uint32_t mutation_resume) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    const uint32_t stack = ctx.r1.u32 - 112;
    REX_STORE_U32(stack, ctx.r1.u32);
    ctx.r1.u32 = stack;
    REX_STORE_U32(ctx.r1.u32 + 132, ctx.r3.u32);
    ctx.r5.u64 = ctx.r1.u64 + 132;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r31.s64 = -2093809664 + 18900;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.lr = mutation_resume - 0x38;
    const auto key = fable2_ui_find_registered_key(base, ctx.r1.u64, ctx.r5.u32, ctx.r3.u32);
    ctx.r9.u64 = key.found;
    ctx.r10.u64 = key.owner;
    if (key.changed_inspected) ctx.r8.u64 = key.inspected;
    ctx.r11.u64 = key.owner;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
    if (!ctx.cr6.eq || key.owner == 0) ppc_trap(ctx, base, 22);
    ctx.r10.u64 = key.found;
    ctx.r11.u64 = key.head;
    ctx.cr6.compare<uint32_t>(key.found, key.head, ctx.xer);
    if (ctx.cr6.eq == insert) {
      if (!insert) ctx.r5.u64 = (key.owner << 32) | key.found;
      Call(insert ? sub_82BFC138 : ProcessAndProcessAndProcess2074_82BFC278, mutation_resume);
    }
    ctx.r1.u64 += 112;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void ValidateHintOwner() const {
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ppc_trap(ctx, base, 22);
      return;
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ppc_trap(ctx, base, 22);
    }
  }

  void FinishHintInsert(PPCFunc* insert, uint32_t resume, bool left) const {
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r5.u64 = left;
    ctx.r7.u64 = ctx.r29.u64;
    Call(insert, resume);
    ctx.r3.u64 = ctx.r30.u64;
    Leave(__restgprlr_27, 144);
  }

  void InsertWithHint(uint32_t entry, uint32_t nil, PPCFunc* insert, PPCFunc* search,
                      PPCFunc* previous, PPCFunc* next) const {
    Enter(__savegprlr_27, entry + 8, 144);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r3.u64;
    REX_STORE_U64(ctx.r1.u32 + 176, ctx.r27.u64);
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
      FinishHintInsert(insert, entry + 0x3C, true);
      return;
    }

    ctx.r28.u64 = REX_LOAD_U32(ctx.r1.u32 + 180);
    const auto hint = fable2_ui_classify_insert_hint(base, ctx.r31.u32, ctx.r28.u32, ctx.r29.u32);
    ctx.r10.u64 = hint.head;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 176);
    ctx.r9.u64 = hint.first;
    ValidateHintOwner();
    const bool is_first = ctx.r28.u32 == hint.first;
    if (!is_first) {
      ValidateHintOwner();
    }
    ctx.r11.u64 = hint.key;
    if (!is_first && ctx.r28.u32 == hint.head) {
      ctx.r6.u64 = hint.parent;
    }
    ctx.r10.u64 = hint.boundary;

    switch (hint.position) {
      case HintPosition::BeforeFirst:
        ctx.cr6.compare<uint32_t>(hint.key, hint.boundary, ctx.xer);
        ctx.r6.u64 = ctx.r28.u64;
        FinishHintInsert(insert, entry + 0x9C, true);
        return;
      case HintPosition::AfterLast:
        ctx.cr6.compare<uint32_t>(hint.boundary, hint.key, ctx.xer);
        FinishHintInsert(insert, entry + 0xEC, false);
        return;
      case HintPosition::BeforeNode: {
        ctx.cr6.compare<uint32_t>(hint.key, hint.boundary, ctx.xer);
        ctx.r3.u64 = ctx.r1.u64 + 80;
        REX_STORE_U64(ctx.r1.u32 + 80, ctx.r27.u64);
        Call(previous, entry + 0x110);
        ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32);
        const auto bound = fable2_ui_resolve_insert_hint(
            base, ctx.r28.u32, ctx.r6.u32, hint.head, ctx.r11.u32, nil, true);
        ctx.r10.u64 = bound.key;
        ctx.cr6.compare<uint32_t>(bound.key, ctx.r11.u32, ctx.xer);
        if (bound.valid) {
          ctx.r11.u64 = bound.link;
          ctx.r10.u64 = bound.nil;
          ctx.cr6.compare<uint32_t>(bound.nil, 0, ctx.xer);
          const bool left = bound.nil == 0;
          if (left) {
            ctx.r6.u64 = ctx.r28.u64;
          }
          FinishHintInsert(insert, entry + (left ? 0x14Cu : 0x1D0u), left);
          return;
        }
        ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
        break;
      }
      case HintPosition::AfterNode: {
        ctx.cr6.compare<uint32_t>(hint.boundary, hint.key, ctx.xer);
        ctx.r3.u64 = ctx.r1.u64 + 80;
        REX_STORE_U64(ctx.r1.u32 + 80, ctx.r27.u64);
        ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
        Call(next, entry + 0x174);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
        ValidateHintOwner();
        ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
        ctx.cr6.compare<uint32_t>(ctx.r6.u32, ctx.r27.u32, ctx.xer);
        const auto bound = fable2_ui_resolve_insert_hint(
            base, ctx.r28.u32, ctx.r6.u32, ctx.r27.u32, REX_LOAD_U32(ctx.r29.u32), nil, false);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32);
          ctx.r10.u64 = bound.key;
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, bound.key, ctx.xer);
        }
        if (bound.valid) {
          ctx.r11.u64 = bound.link;
          ctx.r10.u64 = bound.nil;
          ctx.cr6.compare<uint32_t>(bound.nil, 0, ctx.xer);
          const bool left = bound.nil == 0;
          if (!left) {
            ctx.r6.u64 = ctx.r28.u64;
          }
          FinishHintInsert(insert, entry + (left ? 0x14Cu : 0x1D0u), left);
          return;
        }
        break;
      }
      case HintPosition::Search:
        if (is_first) {
          ctx.cr6.compare<uint32_t>(hint.key, hint.boundary, ctx.xer);
        } else {
          ctx.cr6.compare<uint32_t>(hint.boundary, hint.key, ctx.xer);
        }
        break;
    }

    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(search, entry + 0x1EC);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    const auto result = fable2_ui_store_cursor(base, ctx.r30.u32, ctx.r11.u32);
    ctx.r10.u64 = result.owner;
    ctx.r9.u64 = result.node;
    Leave(__restgprlr_27, 144);
  }

  void EraseRegistryNode(uint32_t entry, uint32_t nil, PPCFunc* advance, PPCFunc* destroy) const {
    Enter(__savegprlr_25, entry + 8, 224);
    const uint32_t cursor = ctx.r1.u32 + 256;
    REX_STORE_U64(cursor, ctx.r5.u64);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r31.u64 = REX_LOAD_U32(cursor + 4);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r27.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + nil);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ReportTreeError(entry + 0x3C, 5600);
    }
    ctx.r3.u64 = ctx.r1.u64 + 256;
    ctx.r26.u64 = ctx.r31.u64;
    Call(advance, entry + 0x90);

    const auto erased = fable2_ui_unlink_registry_tree_node(
        base, ctx.r28.u32, ctx.r26.u32, REX_LOAD_U32(cursor + 4), nil);
    if (erased.changed_r4) {
      ctx.r4.u64 = erased.r4;
    }
    if (erased.changed_r8) {
      ctx.r8.u64 = erased.r8;
    }
    ctx.r9.u64 = erased.r9;
    ctx.r10.u64 = erased.r10;
    ctx.r11.u64 = erased.r11;
    ctx.cr6.compare<uint32_t>(erased.compare_left, erased.compare_right, ctx.xer);
    ctx.r29.u64 = erased.child;
    ctx.r31.u64 = erased.parent;
    if (erased.removed_black) {
      ctx.r30.u64 = 1;
    }
    if (destroy) {
      ctx.r3.u64 = ctx.r26.u64 + 16;
      Call(destroy, entry + 0x3F4);
    }
    ctx.r3.u64 = ctx.r26.u64;
    Call(Free_Thunk_824FE010, entry + (destroy ? 0x3FC : 0x3F4));
    const auto result = fable2_ui_finish_registry_erase(base, ctx.r28.u32, ctx.r25.u32, cursor);
    ctx.r11.u64 = result.count;
    ctx.r3.u64 = ctx.r25.u64;
    ctx.cr6.compare<uint32_t>(result.count, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = result.cursor;
    } else {
      ctx.r10.u64 = result.cursor;
      ctx.r9.u64 = result.count - 1;
    }
    Leave(__restgprlr_25, 224);
  }

  void MoveIterator(uint32_t nil_offset, bool backwards) const {
    const auto move = fable2_ui_move_iterator(base, ctx.r3.u32, nil_offset, backwards);
    for (uint32_t number = 0; number < move.traps; ++number) {
      ppc_trap(ctx, base, 22);
    }
    ctx.r11.u64 = move.bound;
    ctx.r10.u64 = move.cursor;
    if (move.evaluated_scratch_link) {
      ctx.r9.u64 = move.scratch_link;
    }
    ctx.cr6.compare<uint32_t>(move.compared_left, move.compared_right, ctx.xer);
  }

  void CountRange(PPCFunc* advance, uint32_t entry_resume, uint32_t step_resume) const {
    Enter(__savegprlr_29, entry_resume, 112);
    REX_STORE_U64(ctx.r1.u32 + 128, ctx.r3.u64);
    ctx.r31.u64 = ctx.r5.u64;
    REX_STORE_U64(ctx.r1.u32 + 136, ctx.r4.u64);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 140);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
    for (;;) {
      const auto range = fable2_ui_cursor_range(base, ctx.r1.u32 + 128, ctx.r30.u32, ctx.r29.u32);
      if (!range.valid) {
        ppc_trap(ctx, base, 22);
      }
      ctx.r11.u64 = range.node;
      ctx.cr6.compare<uint32_t>(range.node, ctx.r29.u32, ctx.xer);
      if (range.exhausted) {
        break;
      }

      ctx.r3.u64 = ctx.r1.u64 + 128;
      ctx.r11.u64 = fable2_ui_change_counter(REX_RAW_ADDR(ctx.r31.u32), 1).current;
      Call(advance, step_resume);
    }
    Leave(__restgprlr_29, 112);
  }

  void EraseRange(PPCFunc* clear, PPCFunc* advance, PPCFunc* erase, uint32_t entry_resume,
                  uint32_t clear_resume, uint32_t step_resume, uint32_t erase_resume) const {
    Enter(__savegprlr_27, entry_resume, 144);
    ctx.r31.u64 = ctx.r4.u64;
    REX_STORE_U64(ctx.r1.u32 + 176, ctx.r5.u64);
    ctx.r28.u64 = ctx.r3.u64;
    REX_STORE_U64(ctx.r1.u32 + 184, ctx.r6.u64);
    const auto bounds = fable2_ui_tree_extent(
        base, ctx.r31.u32, REX_LOAD_U64(ctx.r1.u32 + 176), REX_LOAD_U64(ctx.r1.u32 + 184));
    ctx.r10.u64 = bounds.first_owner;
    ctx.r9.u64 = bounds.sentinel;
    ctx.r11.u64 = bounds.first_in_tree;
    if (bounds.first_owner == 0 || bounds.first_owner != ctx.r31.u32) {
      ppc_trap(ctx, base, 22);
    }
    ctx.r8.u64 = bounds.first;
    ctx.r29.u64 = bounds.last;
    ctx.r30.u64 = bounds.last_owner;
    if (bounds.first == bounds.first_in_tree && (bounds.last_owner == 0 || bounds.last_owner != ctx.r31.u32)) {
      ppc_trap(ctx, base, 22);
    }

    if (bounds.whole_tree) {
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r9.u32, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      Call(clear, clear_resume);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
      REX_STORE_U32(ctx.r28.u32, ctx.r31.u32);
      ctx.r3.u64 = ctx.r28.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
      REX_STORE_U32(ctx.r28.u32 + 4, ctx.r10.u32);
      Leave(__restgprlr_27, 144);
      return;
    }

    for (;;) {
      // The guest keeps the first iterator's owner in r10 between calls.
      const auto range = fable2_ui_cursor_range(base, ctx.r1.u32 + 176, ctx.r30.u32, ctx.r29.u32);
      if (!range.valid) {
        ppc_trap(ctx, base, 22);
      }
      ctx.r11.u64 = range.node;
      ctx.cr6.compare<uint32_t>(range.node, ctx.r29.u32, ctx.xer);
      if (range.exhausted) {
        break;
      }
      ctx.r3.u64 = ctx.r1.u64 + 176;
      ctx.r27.u64 = ctx.r5.u64;
      Call(advance, step_resume);
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(erase, erase_resume);
      ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 176);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 176);
    }
    REX_STORE_U64(ctx.r28.u32, ctx.r5.u64);
    ctx.r3.u64 = ctx.r28.u64;
    Leave(__restgprlr_27, 144);
  }

  void EraseByKey(PPCFunc* find, PPCFunc* count, PPCFunc* erase, uint32_t entry_resume,
                  uint32_t find_resume, uint32_t count_resume, uint32_t erase_resume) const {
    Enter(__savegprlr_29, entry_resume, 144);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(find, find_resume);

    ctx.r11.u64 = 0;
    ctx.r5.u64 = ctx.r1.u64 + 84;
    ctx.r6.u64 = REX_LOAD_U8(ctx.r1.u32 + 80);
    const auto bounds = fable2_ui_erase_key_bounds(base, ctx.r1.u32 + 96, ctx.r5.u32);
    ctx.r31.u64 = bounds.last;
    ctx.r30.u64 = bounds.first;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(count, count_resume);
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(erase, erase_resume);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    Leave(__restgprlr_29, 144);
  }

  void InsertByKey(uint32_t nil_offset, PPCFunc* insert, PPCFunc* predecessor, uint32_t entry_resume,
                   uint32_t prepend_resume, uint32_t previous_resume, uint32_t insert_resume) const {
    Enter(__savegprlr_26, entry_resume, 144);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r26.u64 = 1;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r5.u64;
    const auto search = fable2_ui_find_insert_position(base, ctx.r28.u32, ctx.r27.u32, nil_offset);
    ctx.r29.u64 = search.chose_left;
    ctx.r31.u64 = search.parent;
    if (search.searched) {
      ctx.r10.u64 = search.query;
      ctx.r9.u64 = search.sentinel;
      ctx.r8.u64 = uint64_t{search.query} - search.tested_key;
      ctx.xer.ca = search.query >= search.tested_key;
      ctx.r7.u64 = ctx.xer.ca ? 0 : UINT64_MAX;
    } else {
      ctx.r10.u64 = search.sentinel;
    }
    ctx.r11.u64 = ctx.r29.u8;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r28.u32);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.eq) {
        InsertAt(insert, prepend_resume, 1);
        return;
      }
      Call(predecessor, previous_resume);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
    if (fable2_ui_accept_insert_position(ctx.r9.u32, ctx.r10.u32)) {
      InsertAt(insert, insert_resume, ctx.r29.u64);
      return;
    }
    ctx.r11.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
    ctx.r10.u64 = 0;
    ctx.r3.u64 = ctx.r30.u64;
    REX_STORE_U8(ctx.r30.u32 + 8, 0);
    REX_STORE_U64(ctx.r30.u32, ctx.r11.u64);
    Leave(__restgprlr_26, 144);
  }

  void InsertAt(PPCFunc* insert, uint32_t resume, uint64_t side) const {
    ctx.r7.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = side;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(insert, resume);
    ctx.r11.u64 = ctx.r3.u64;
    const auto result = fable2_ui_store_insert_result(base, ctx.r30.u32, ctx.r11.u32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = result.owner;
    ctx.r9.u64 = result.node;
    Leave(__restgprlr_26, 144);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                            \
    if (fable2::functrace::enabled()) {                    \
      __imp__##symbol(ctx, base);                          \
      return;                                             \
    }                                                     \
    UiTree{ctx, base}.operation(__VA_ARGS__);              \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTree.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
