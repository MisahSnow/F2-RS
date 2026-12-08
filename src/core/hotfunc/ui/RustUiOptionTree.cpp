#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiOptionTree.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(Destruct20ByteNode_82C475D8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1914_82C010E0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1763_82C01150);
DECLARE_REX_FUNC(ConstructAndIncrementCounter_82BFF710);
DECLARE_REX_FUNC(ProcessAndDispatchSubVirtual2_82C021B8);

namespace {

constexpr int64_t kTables = -2113863680;
struct NodeRegistration { int64_t owner_table, tree_table; };
struct BranchEnds { uint32_t head, tail; };
struct ChainCount {
  uint64_t count;
  uint32_t link, owner, compared_left, compared_right;
  bool has_link, has_owner;
};

extern "C" {
int64_t fable2_ui_option_tree_set_table(uint8_t*, uint32_t, uint32_t);
void fable2_ui_option_tree_initialize_node(uint8_t*, uint32_t);
NodeRegistration fable2_ui_option_tree_link_owner(uint8_t*, uint32_t, uint32_t);
BranchEnds fable2_ui_option_tree_branch(uint8_t*, uint32_t);
ChainCount fable2_ui_option_tree_count(uint8_t*, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct OptionTreeCall : fable2::ui::GuestFrame {
  void Invoke(uint32_t record, uint32_t slot, uint32_t resume) const {
    const auto call = fable2::ui::fable2_ui_text_widget_method(base, record, slot);
    ctx.r11.u64 = call.table;
    ctx.r10.u64 = call.method;
    ctx.ctr.u64 = call.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void AddString() const {
    Enter(__savegprlr_28, 0x82C023B0, 128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = 28;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C023C8);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(AtomicIncrement3_821F7798, 0x82C023D8);
      ctx.r3.u64 = ctx.r31.u64 + 8;
      Call(ResetTreeObj_82C474C8, 0x82C023E0);
    } else {
      ctx.r31.u64 = 0;
    }
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(Construct16Byte_82275368, 0x82C023F4);
    fable2_ui_font_set_child(base, ctx.r31.u32, 4, ctx.r28.u32);
    ctx.r4.u64 = ctx.r30.u64 + 4;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r4.u64 + 4;
    Call(Tree_GetOrCreate_82C46CF8, 0x82C02408);
    Leave(__restgprlr_28, 128);
  }

  void ReleaseString(uint64_t node, uint32_t resume) const {
    ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(node), 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r3.u64 = node + 8;
    Call(NoOp_Stub_829CE870, resume);
    ctx.r3.u64 = node;
    Call(DestructRefCounted_82214F08, resume + 8);
    ctx.r3.u64 = node;
    Call(Free_Thunk_824FE010, resume + 16);
  }

  void DestroyTree() const {
    Enter(__savegprlr_27, 0x82C02480, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r27.u64 = ctx.r29.u64 + 8;
    ctx.r10.s64 = fable2_ui_option_tree_set_table(base, ctx.r29.u32, 0);
    ctx.r3.u64 = ctx.r27.u64;
    Call(FindChainValue_82C469F0, 0x82C024A0);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r30.u64 = ctx.r29.u64 + 4;
      ctx.r28.u64 = ctx.r30.u64 + 4;
      do {
        ctx.r5.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r28.u64;
        Call(Tree_Process_Wrapper_82C47470, 0x82C024C4);
        ReleaseString(ctx.r31.u64, 0x82C024D4);
        ctx.r3.u64 = ctx.r27.u64;
        Call(FindChainValue_82C469F0, 0x82C024EC);
        ctx.r31.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    ctx.r10.s64 = kTables;
    ctx.r11.u64 = ctx.r29.u64 + 4;
    ctx.r9.s64 = fable2_ui_option_tree_set_table(base, ctx.r29.u32, 1);
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Call(Destruct20ByteNode_82C475D8, 0x82C02510);
    Leave(__restgprlr_27, 128);
  }

  void RemoveString() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ConstructRefCounted_8222CF18, 0x82C0253C);
    ctx.r31.u64 += 4;
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C02554);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, 0x82C02560);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(Tree_Process_Wrapper_82C47470, 0x82C02570);
    ReleaseString(ctx.r30.u64, 0x82C02580);
    LeaveInline(112, true);
  }

  void BeginMember(uint32_t entry, uint32_t lookup) const {
    Enter(__savegprlr_28, entry, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r29.u64 + 4;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessElements_Vcall4_82C46C10, lookup);
  }

  void AddMember() const {
    BeginMember(0x82C02618, 0x82C0263C);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1914_82C010E0, 0x82C026A0);
    } else {
      ctx.r3.u64 = 28;
      Call(Allocate_OrDbgBreak_8221F388, 0x82C0264C);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64 + 8;
        fable2_ui_option_tree_initialize_node(base, ctx.r31.u32);
        Call(ResetTreeObj_82C474C8, 0x82C0266C);
      } else {
        ctx.r31.u64 = 0;
      }
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1914_82C010E0, 0x82C02680);
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r28.u64;
      Call(Tree_GetOrCreate_82C46CF8, 0x82C02690);
    }
    Leave(__restgprlr_28, 128);
  }

  void RemoveMember() const {
    BeginMember(0x82C026B0, 0x82C026D4);
    ctx.r31.u64 = ctx.r3.u64;
    const auto ends = fable2_ui_option_tree_branch(base, ctx.r31.u32);
    ctx.r11.u64 = ends.head;
    ctx.r10.u64 = ends.tail;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    const bool last = ctx.cr6.eq;
    if (last) {
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r28.u64;
      Call(Tree_Process_Wrapper_82C47470, 0x82C026F8);
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1763_82C01150, last ? 0x82C02704 : 0x82C02728);
    if (last) {
      ctx.r3.u64 = ctx.r31.u64 + 8;
      Call(NoOp_Stub_829CE870, 0x82C0270C);
      ctx.r3.u64 = ctx.r31.u64;
      Call(Free_Thunk_824FE010, 0x82C02714);
    }
    Leave(__restgprlr_28, 128);
  }

  void CountMembers() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    ctx.r11.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r11.u64;
    ctx.r5.u64 = ctx.r11.u64;
    ctx.r3.u64 += 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C02754);
    ctx.r10.u64 = ctx.r3.u64;
    const auto chain = fable2_ui_option_tree_count(base, ctx.r10.u32);
    ctx.r3.u64 = chain.count;
    if (chain.has_link) ctx.r11.u64 = chain.link;
    if (chain.has_owner) ctx.r9.u64 = chain.owner;
    ctx.cr6.compare<uint32_t>(chain.compared_left, chain.compared_right, ctx.xer);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void ConstructOwner() const {
    Enter(__savegprlr_28, 0x82C02E90, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r10.s64 = kTables;
    ctx.r9.s64 = fable2_ui_option_tree_set_table(base, ctx.r31.u32, 0);
    ctx.r11.u64 = ctx.r31.u64 + 4;
    ctx.r8.s64 = fable2_ui_option_tree_set_table(base, ctx.r31.u32, 1);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = ctx.r11.u64 + 4;
    ctx.r28.u64 = ctx.r5.u64;
    Call(Construct20ByteNode_82C474E0, 0x82C02EC4);

    const auto link = fable2_ui_option_tree_link_owner(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r7.s64 = kTables;
    ctx.r6.s64 = kTables;
    ctx.r5.s64 = link.tree_table;
    ctx.r4.s64 = link.owner_table;
    ctx.r29.u64 = ctx.r31.u64 + 16;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Invoke(ctx.r30.u32, 4, 0x82C02F00);
    }
    ctx.r3.u64 = ctx.r31.u64 + 20;
    Call(ConstructAndIncrementCounter_82BFF710, 0x82C02F08);
    ctx.r11.u64 = ctx.r28.u8;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2093809664;
      ctx.r10.s64 = -2113929216;
      ctx.r5.s64 = ctx.r11.s64 + 19064;
      ctx.r4.s64 = ctx.r10.s64 + 3224;
      Call(ProcessAndDispatchSubVirtual2_82C021B8, 0x82C02F2C);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = fable2_ui_text_record_argument(base, ctx.r29.u32, 0);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          Invoke(ctx.r3.u32, 8, 0x82C02F54);
          ctx.r9.u64 = 0;
          fable2_ui_font_set_child(base, ctx.r29.u32, 0, 0);
        }
      }
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_28, 128);
  }

  void ConstructMember() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.r10.s64 = fable2_ui_option_tree_set_table(base, ctx.r31.u32, 2);
    Call(Construct20ByteNode_82C474E0, 0x82C032D8);
    ctx.r9.s64 = kTables;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.s64 = fable2_ui_option_tree_set_table(base, ctx.r31.u32, 2);
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)      \
  extern "C" REX_FUNC(symbol) {                         \
    if (fable2::functrace::enabled()) {                  \
      __imp__##symbol(ctx, base);                        \
      return;                                           \
    }                                                   \
    OptionTreeCall{{ctx, base}}.operation(__VA_ARGS__);  \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiOptionTree.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
