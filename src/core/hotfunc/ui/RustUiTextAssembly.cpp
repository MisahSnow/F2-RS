#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <array>
#include <cstring>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextAssembly.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_21);
DECLARE_REX_FUNC(__restgprlr_21);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(BinarySearch_82C0BC08);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(Construct20ByteNode_82C474E0);
DECLARE_REX_FUNC(ConstructAndIncrementCounter_82BFF710);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(DestructAndSetDescriptor_82BFF750);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1068_82BFFA40);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1134_82C0D9D0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1344_82C04138);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1923_82BFFBD8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1964_82BFF7A0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1965_82BFFEA8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1981_82BFC7F8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1983_82C0B850);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1984_82C0CC38);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1985_82C0D738);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1986_82C0D8B8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1987_82C0DEA8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1988_82C0E010);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1989_82C0E098);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2194_82BFC810);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2195_82BFC8D0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2468_82BFC8A0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2469_82BFC8B8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess367_82C00760);
DECLARE_REX_FUNC(ProcessAndValidateAndProcess3_8273F9D8);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess10_82C0B768);
DECLARE_REX_FUNC(ProcessElements_Vcall4_82C46C10);
DECLARE_REX_FUNC(StoreDescriptor_Thunk_82C00008);
DECLARE_REX_FUNC(Tree_GetOrCreate_82C46CF8);
DECLARE_REX_FUNC(Tree_Process_Wrapper_82C47470);
DECLARE_REX_FUNC(UIText_FrameRenderIter);
DECLARE_REX_FUNC(sub_82BFF7D8);
DECLARE_REX_FUNC(sub_82BFFBB0);
DECLARE_REX_FUNC(sub_82BFFC20);
DECLARE_REX_FUNC(sub_82C00028);
DECLARE_REX_FUNC(sub_82C04F58);
DECLARE_REX_FUNC(sub_82C0B150);
DECLARE_REX_FUNC(sub_82C0CC98);
DECLARE_REX_FUNC(sub_82C0E400);

namespace {

constexpr int64_t kDescriptors = -2113863680;
constexpr int64_t kFloatDefaults = -2113929216;

struct ContainerTables { int64_t object, reference, registry; };
struct ContainerLayout { double value; uint32_t registers[4][4]; };
struct Resource { uint32_t value, reference; };
struct AssetCount { uint64_t remaining; bool had_reference; };
struct SearchResult { uint32_t status, offset, record; };
struct Defaults { uint32_t available, retained, capacity; bool used; };
struct StyleOption { uint64_t index; uint32_t array, offset, record, key; };
struct StyleLink { uint32_t first_test, last_test, last_tail; bool can_attach, reused_tail; };
struct ChildStatus { uint32_t flags; bool active; };
struct Retirement { bool visited, changed_tail; uint32_t tail; };
struct ChildPosition { uint32_t owner, next, next_owner; };
struct UnlinkResult { uint32_t owner, previous, next; };
struct TreeCursor { uint32_t head, node; uint64_t cursor; };

extern "C" {
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
void fable2_ui_text_lifetime_attach_event(uint8_t*, uint32_t, uint32_t, uint32_t);
ChildPosition fable2_ui_text_resources_next(uint8_t*, uint32_t, uint32_t, uint32_t);
UnlinkResult fable2_ui_unlink_node(uint8_t*, uint32_t, uint32_t, uint32_t);
TreeCursor fable2_ui_text_registry_begin(uint8_t*, uint32_t, uint32_t, bool);
ContainerTables fable2_ui_text_assembly_open_container(uint8_t*, uint32_t);
void fable2_ui_text_assembly_init_container(uint8_t*, uint32_t, uint32_t);
ContainerLayout fable2_ui_text_assembly_layout(uint8_t*, uint32_t, uint32_t);
Resource fable2_ui_text_assembly_copy_resource(uint8_t*, uint32_t, uint32_t);
AssetCount fable2_ui_text_assembly_count_resource(uint8_t*, uint32_t, bool);
SearchResult fable2_ui_text_assembly_result(uint8_t*, uint32_t, uint32_t, uint32_t);
Defaults fable2_ui_text_assembly_default_status(uint8_t*, uint32_t);
StyleOption fable2_ui_text_assembly_style_option(uint8_t*, uint32_t, uint32_t, uint64_t);
StyleLink fable2_ui_text_assembly_attach_option(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
ChildStatus fable2_ui_text_assembly_child_status(uint8_t*, uint32_t);
Retirement fable2_ui_text_assembly_retire_children(uint8_t*, uint32_t, uint32_t);
int64_t fable2_ui_text_assembly_event(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
}

struct TextAssemblyCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Set(uint32_t object, uint32_t offset, uint32_t value) const {
    fable2_ui_font_set_child(base, object, offset, value);
  }

  void Compare(uint32_t value) const {
    ctx.cr6.compare<uint32_t>(value, 0, ctx.xer);
  }

  void LoadMethod(uint32_t slot, PPCRegister& method) const {
    const auto callback = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = callback.table;
    method.u64 = callback.method;
    ctx.ctr.u64 = callback.method;
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    LoadMethod(slot, ctx.r10);
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void InvokeTail(uint32_t slot) const {
    LoadMethod(slot, ctx.r10);
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void ReleaseReference(uint32_t reference, uint32_t resume) const {
    ctx.r3.u64 = reference;
    Compare(reference);
    if (!ctx.cr6.eq) Invoke(4, resume);
  }

  void AddReference(uint64_t object, uint32_t offset, PPCRegister& reference, uint32_t resume) const {
    ctx.xer.ca = static_cast<uint32_t>(object) > UINT32_MAX - offset;
    reference.u64 = object + offset;
    ctx.cr0.compare<int32_t>(reference.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = reference.u64;
      Invoke(0, resume);
    }
  }

  void EnterBare(uint32_t size) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(size);
  }

  void LeaveBare(uint32_t size) const {
    ctx.r1.u64 += size;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void RegisterTextHandlers() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    constexpr std::array<PPCFunc*, 4> resolve{
        sub_82C43D70, sub_82C424C0, sub_82C41530, sub_82C40808};
    for (uint32_t index = 0; index < resolve.size(); ++index) {
      const uint32_t resume = 0x82C00C40 + 16 * index;
      Call(resolve[index], resume);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82C00028, resume + 12);
    }
    LeaveInline(96, false);
  }

  void RefreshText() const {
    EnterBare(96);
    Call(sub_82C43FD0, 0x82C00CA0);
    Call(Stub_ReturnZero_831FD318, 0x82C00CA4);
    LeaveBare(96);
  }

  void ReleaseTextHandlers() const {
    EnterBare(96);
    Call(sub_82C45FC0, 0x82C00CC8);
    Call(sub_82C0B150, 0x82C00CCC);
    Call(sub_82C44E20, 0x82C00CD0);
    Call(sub_82C0B150, 0x82C00CD4);
    LeaveBare(96);
  }

  void SetTextReference() const {
    ctx.r11.u64 = Field(ctx.r3.u32, 8);
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Construct16Byte_82275368(ctx, base);
  }

  void ReleaseTextRecords() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64 + 56;
    Call(NoOp_Stub_829CE870, 0x82C03C0C);
    ctx.r3.u64 = ctx.r31.u64 + 28;
    Call(NoOp_Stub_829CE870, 0x82C03C14);
    LeaveInline(96, false);
  }

  void RenderFrame() const {
    ctx.r11.s64 = -2093809664;
    ctx.r4.s64 = -1;
    ctx.r3.s64 = ctx.r11.s64 + 19104;
    UIText_FrameRenderIter(ctx, base);
  }

  void SubmitText() const {
    EnterBare(112);
    ctx.r10.u64 = ctx.r9.u64;
    ctx.r9.u64 = ctx.r8.u64;
    ctx.r8.u64 = ctx.r7.u64;
    ctx.r5.u64 = ctx.r4.u64;
    ctx.r7.u64 = ctx.r6.u64;
    ctx.r4.u64 = 1;
    Call(ProcessAndProcessAndProcess1344_82C04138, 0x82C04270);
    LeaveBare(112);
  }

  void ClearTextRegistry() const {
    ctx.r3.u64 = 0;
    sub_82C04F58(ctx, base);
  }

  void Forward(int32_t offset, PPCFunc* target) const {
    if (offset >= 0) ctx.r3.u64 = Field(ctx.r3.u32, static_cast<uint32_t>(offset));
    target(ctx, base);
  }

  void InitializeTextContainer() const {
    Enter(__savegprlr_29, 0x82C0F6A0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    const auto tables = fable2_ui_text_assembly_open_container(base, ctx.r31.u32);
    ctx.r10.s64 = kFloatDefaults;
    ctx.r9.s64 = tables.object;
    ctx.r30.u64 = 0;
    ctx.r8.s64 = tables.reference;
    ctx.r7.s64 = kDescriptors;
    ctx.r11.u64 = ctx.r31.u64 + 40;
    ctx.r6.s64 = tables.registry;
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Call(Construct20ByteNode_82C474E0, 0x82C0F6FC);
    ctx.r5.s64 = kDescriptors;
    ctx.r4.u64 = 1;
    ctx.r29.u64 = ctx.r31.u64 + 96;
    ctx.r3.u64 = ctx.r29.u64;
    fable2_ui_text_assembly_init_container(base, ctx.r31.u32, static_cast<uint32_t>(tables.registry));
    Call(AtomicIncrement3_821F7798, 0x82C0F728);
    ctx.r11.s64 = -2113011712;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r4.s64 = ctx.r11.s64 - 11832;
    Call(Construct16Byte_82275368, 0x82C0F738);
    ctx.r10.s64 = kFloatDefaults;
    ctx.r9.u64 = ctx.r1.u64 + 80;
    ctx.r8.u64 = ctx.r1.u64 + 84;
    ctx.r7.u64 = ctx.r8.u64;
    ctx.r6.u64 = ctx.r9.u64;
    ctx.fpscr.disableFlushMode();
    const auto layout = fable2_ui_text_assembly_layout(base, ctx.r31.u32, ctx.r1.u32 + 80);
    ctx.f0.f64 = layout.value;
    ctx.r5.u64 = 80;
    ctx.r3.u64 = ctx.r31.u64;
    std::memcpy(ctx.v63.u8, layout.registers[0], 16);
    std::memcpy(ctx.v62.u8, layout.registers[1], 16);
    std::memcpy(ctx.v61.u8, layout.registers[2], 16);
    std::memcpy(ctx.v60.u8, layout.registers[3], 16);
    Leave(__restgprlr_29, 128);
  }

  void MakeTextContainer() const {
    Enter(__savegprlr_27, 0x82C0F8E8, 128);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r3.u64 = 112;
    ctx.r28.u64 = ctx.r4.u64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0F8FC);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      Call(sub_82C0F698, 0x82C0F908);
      ctx.r31.u64 = ctx.r3.u64;
      Compare(ctx.r31.u32);
    }
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 0;
      fable2_ui_text_buffer_clear_pair(base, ctx.r27.u32, false);
    } else {
      ctx.r30.u64 = ctx.r31.u64 + 52;
      AddReference(ctx.r28.u64, 4, ctx.r29, 0x82C0F94C);
      ReleaseReference(Field(ctx.r30.u32, 4), 0x82C0F968);
      fable2_ui_text_lifetime_attach_event(base, ctx.r30.u32, ctx.r28.u32, ctx.r29.u32);
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r28.u64 + 28;
      Call(sub_82C0E400, 0x82C0F97C);
      ctx.r5.u64 = ctx.r31.u64 + 4;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r27.u64;
      Call(ProcessAndProcessAndProcess367_82C00760, 0x82C0F98C);
    }
    ctx.r3.u64 = ctx.r27.u64;
    Leave(__restgprlr_27, 128);
  }

  void PackResource(uint32_t out, uint32_t pair, uint32_t resume) const {
    const auto packed = fable2_ui_text_assembly_copy_resource(base, out, pair);
    ctx.r10.u64 = packed.value;
    ctx.r3.u64 = packed.reference;
    Compare(packed.reference);
    if (!ctx.cr6.eq) Invoke(0, resume);
  }

  void AllocateTextResource() const {
    ctx.r3.u64 = 36;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0F434);
    ctx.r27.u64 = 0;
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      Call(sub_82C0CC98, 0x82C0F444);
      ctx.r31.u64 = ctx.r3.u64;
    } else {
      ctx.r31.u64 = 0;
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r28.u64 = ctx.r31.u64 + 28;
    Call(ProcessAndProcessAndProcess1965_82BFFEA8, 0x82C0F45C);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C0F468);
    ReleaseReference(Field(ctx.r1.u32, 84), 0x82C0F484);
    fable2_ui_text_buffer_clear_pair(base, ctx.r1.u32 + 80, true);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ConstructAndIncrementCounter_82BFF710, 0x82C0F494);
    ctx.r11.s64 = kDescriptors;
    ctx.r10.s64 = -2113273856;
    ctx.r4.s64 = ctx.r11.s64 - 21124;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r27.s64 = ctx.r10.s64 + 25240;
    Call(sub_82BFF7D8, 0x82C0F4AC);
    ctx.r4.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C0F4B4);
    ctx.r4.u64 = ctx.r27.u64;
    Call(sub_82BFF7D8, 0x82C0F4BC);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r28.u64 = Field(ctx.r28.u32, 0);
    ctx.r27.u64 = Field(ctx.r28.u32, 0);
    Call(ProcessAndProcessAndProcess1068_82BFFA40, 0x82C0F4CC);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r9.u64 = Field(ctx.r27.u32, 0);
    ctx.r3.u64 = ctx.r28.u64;
    ctx.ctr.u64 = ctx.r9.u64;
    ctx.lr = 0x82C0F4E0;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(DestructAndSetDescriptor_82BFF750, 0x82C0F4E8);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(CopyAssign_RefCounted2_82265160, 0x82C0F4F4);
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r29.u64 + 4;
    Call(Tree_GetOrCreate_82C46CF8, 0x82C0F504);
  }

  void GetTextResource() const {
    Enter(__savegprlr_26, 0x82C0F400, 160);
    ctx.r29.u64 = ctx.r4.u64 + 40;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r29.u64 + 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C0F420);
    ctx.r31.u64 = ctx.r3.u64;
    Compare(ctx.r31.u32);
    if (ctx.cr6.eq) AllocateTextResource();
    ctx.r11.u64 = fable2_ui_text_assembly_count_resource(base, ctx.r31.u32, true).remaining;
    PackResource(ctx.r26.u32, ctx.r31.u32 + 28, 0x82C0F538);
    ctx.r3.u64 = ctx.r26.u64;
    Leave(__restgprlr_26, 160);
  }

  void ReleaseTextResource() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64 + 40;
    ctx.r6.u64 = ctx.r4.u64;
    ctx.r5.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r30.u64 + 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C10414);
    ctx.r31.u64 = ctx.r3.u64;
    const auto count = fable2_ui_text_assembly_count_resource(base, ctx.r31.u32, false);
    ctx.xer.ca = count.had_reference;
    ctx.r11.u64 = count.remaining;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r30.u64 + 4;
      Call(Tree_Process_Wrapper_82C47470, 0x82C10438);
      ctx.r30.u64 = ctx.r31.u64 + 28;
      ReleaseReference(Field(ctx.r31.u32, 32), 0x82C10458);
      ctx.r11.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64 + 8;
      fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
      Call(NoOp_Stub_829CE870, 0x82C1046C);
      ctx.r3.u64 = ctx.r31.u64;
      Call(DestructRefCounted_82214F08, 0x82C10474);
      ctx.r3.u64 = ctx.r31.u64;
      Call(Free_Thunk_824FE010, 0x82C1047C);
    }
    LeaveInline(112, true);
  }

  void CopyReferencedResource() const {
    Enter(__savegprlr_29, 0x82C0FAD8, 128);
    ctx.r30.u64 = ctx.r4.u64;
    Set(ctx.r1.u32, 164, ctx.r5.u32);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r1.u64 + 164;
    ctx.r11.u64 = Field(ctx.r30.u32, 12);
    ctx.r11.u64 = Field(ctx.r11.u32, 4);
    ctx.r29.u64 = ctx.r11.u64 + 92;
    ctx.r3.u64 = ctx.r29.u64;
    Call(BinarySearch_82C0BC08, 0x82C0FB04);
    const auto result = fable2_ui_text_assembly_result(base, ctx.r29.u32, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r9.u64 = result.status;
    Compare(result.status);
    ctx.r10.u64 = result.record;
    ctx.r11.u64 = Field(ctx.r30.u32, 8);
    ctx.r6.u64 = ctx.r10.u64 + 4;
    ctx.r4.u64 = ctx.r11.u64 + 40;
    ctx.r5.u64 = ctx.r6.u64;
    ctx.r3.u64 = ctx.r4.u64 + 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C0FB3C);
    ctx.r11.u64 = ctx.r3.u64 + 28;
    PackResource(ctx.r31.u32, ctx.r11.u32, 0x82C0FB68);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 128);
  }

  void Measure(uint64_t text, uint32_t owner, uint32_t resume) const {
    ctx.r3.u64 = text + 96;
    ctx.r5.u64 = Field(owner, 8);
    ctx.r4.u64 = Field(static_cast<uint32_t>(text), 648);
    Call(ProcessAndProcessAndProcess680_82C497C0, resume);
  }

  uint32_t NextRenderer() const {
    const auto next = fable2_ui_text_resources_next(base, ctx.r28.u32, ctx.r26.u32, 56);
    ctx.r11.u64 = next.owner;
    ctx.cr6.compare<uint32_t>(next.owner, ctx.r26.u32, ctx.xer);
    if (!ctx.cr6.eq) return 0;
    ctx.r11.u64 = next.next;
    Compare(next.next);
    if (!next.next) return 0;
    ctx.r10.u64 = next.next_owner;
    ctx.cr6.compare<uint32_t>(next.next_owner, ctx.r26.u32, ctx.xer);
    return ctx.cr6.eq ? next.next : 0;
  }

  void SendRendererUpdate() const {
    ctx.xer.ca = ctx.r30.u32 > UINT32_MAX - 108;
    ctx.r31.u64 = ctx.r30.u64 + 108;
    ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    fable2_ui_text_assembly_event(base, ctx.r1.u32 + 80, ctx.r27.u32, ctx.r25.u32, 0, 0);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(0, 0x82C0ECC8);
      ReleaseReference(Field(ctx.r1.u32, 96), 0x82C0ECE4);
    }
    Set(ctx.r1.u32, 96, ctx.r31.u32);
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = ctx.f31.f64;
    Set(ctx.r1.u32, 92, ctx.r30.u32);
    ctx.r5.u64 = 0;
    ctx.r3.u64 = Field(ctx.r28.u32, 28);
    Invoke(12, 0x82C0ED08);
    ctx.r6.u64 = ctx.r27.u64;
    ctx.r5.u64 = ctx.r25.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r28.u64;
    Call(ProcessAndProcessAndProcess1134_82C0D9D0, 0x82C0ED1C);
    Set(ctx.r1.u32, 80, ctx.r24.u32);
    ReleaseReference(Field(ctx.r1.u32, 96), 0x82C0ED3C);
    Set(ctx.r1.u32, 96, 0);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Set(ctx.r1.u32, 92, 0);
    Call(StoreDescriptor_Thunk_82C00008, 0x82C0ED4C);
  }

  void RetireRenderer() const {
    ctx.r6.u64 = ctx.r28.u64 + 36;
    ctx.r8.u64 = 0;
    const auto children = fable2_ui_text_assembly_retire_children(
        base, ctx.r6.u32, ctx.r27.u32 + 12);
    if (children.visited) ctx.r7.u64 = ctx.r27.u64 + 12;
    if (children.changed_tail) ctx.r9.u64 = children.tail;
    const auto detached = fable2_ui_unlink_node(base, ctx.r26.u32, ctx.r28.u32, 56);
    if (detached.owner == ctx.r26.u32) ctx.cr6.compare<uint32_t>(detached.next, 0, ctx.xer);
    else ctx.cr6.compare<uint32_t>(detached.owner, ctx.r26.u32, ctx.xer);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r28.u64;
    Invoke(48, 0x82C0EEB0);
  }

  void UpdateRenderers() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_23, 0x82C0EC00);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 88, ctx.f31.u64);
    Frame(192);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r25.u64 = ctx.r4.u64;
    Measure(ctx.r25.u64, ctx.r27.u32, 0x82C0EC20);
    ctx.r28.u64 = Field(ctx.r27.u32, 20);
    ctx.r26.u64 = ctx.r27.u64 + 20;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = ctx.f1.f64;
    Compare(ctx.r28.u32);
    if (!ctx.cr6.eq) {
      ctx.r29.u64 = 0;
      ctx.r24.s64 = kDescriptors - 21344;
    }
    while (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r28.u64 + 56;
      ctx.r23.u64 = NextRenderer();
      const auto status = fable2_ui_text_assembly_child_status(base, ctx.r28.u32);
      ctx.r11.u64 = status.flags;
      ctx.r10.u64 = ~ctx.r11.u64;
      ctx.r9.u64 = status.active;
      Compare(ctx.r9.u32);
      if (status.active) {
        ctx.r30.u64 = Field(ctx.r28.u32, 72);
        Compare(ctx.r30.u32);
      }
      if (ctx.cr6.eq) RetireRenderer();
      else SendRendererUpdate();
      ctx.r28.u64 = ctx.r23.u64;
      Compare(ctx.r23.u32);
    }
    ctx.r1.u64 += 192;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 88);
    __restgprlr_23(ctx, base);
  }

  void AddRendererOption() const {
    ctx.r11.u64 = Field(ctx.r23.u32, 4);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r1.u64 + 88;
    ctx.r30.u64 = ctx.r11.u64 + 64;
    ctx.r3.u64 = ctx.r30.u64;
    const auto option = fable2_ui_text_assembly_style_option(
        base, ctx.r11.u32, ctx.r1.u32 + 88, ctx.r27.u64);
    ctx.r10.u64 = option.index;
    ctx.r9.u64 = option.array;
    ctx.r8.u64 = option.offset;
    ctx.r7.u64 = option.record;
    ctx.r28.u64 = option.key;
    Call(BinarySearch_82C0BC08, 0x82C0F054);
    const auto result = fable2_ui_text_assembly_result(base, ctx.r30.u32, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r5.u64 = result.status;
    Compare(result.status);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r30.u32, 0);
      ctx.r10.u64 = result.offset;
    }
    ctx.r30.u64 = result.record;
    ctx.r3.u64 = Field(ctx.r30.u32, 4);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r1.u64 + 96;
    Invoke(32, 0x82C0F090);
    ctx.r29.u64 = ctx.r3.u64;
    Compare(ctx.r29.u32);
    if (ctx.cr6.eq) return;
    ctx.r3.u64 = 24;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0F0A4);
    ctx.r11.u64 = ctx.r3.u64;
    Compare(ctx.r11.u32);
    if (ctx.cr6.eq) ctx.r11.u64 = 0;
    ctx.r10.u64 = ctx.r11.u64 + 4;
    ctx.r9.u64 = ctx.r24.u64 + 36;
    const auto link = fable2_ui_text_assembly_attach_option(
        base, ctx.r11.u32, ctx.r9.u32, ctx.r29.u32, ctx.r30.u32, ctx.r28.u32);
    ctx.r7.u64 = link.reused_tail ? link.last_tail : link.first_test;
    ctx.r8.u64 = link.last_test;
  }

  void CreateRenderer() const {
    Enter(__savegprlr_21, 0x82C0EED0, 208);
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r21.u64 = ctx.r3.u64;
    ctx.r23.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r6.u64;
    ctx.r25.u64 = ctx.r7.u64;
    ctx.r22.u64 = ctx.r8.u64;
    ctx.r30.u64 = ctx.r9.u64;
    Compare(ctx.r28.u32);
    if (ctx.cr6.eq) {
      ctx.r31.u64 = 0;
      fable2_ui_text_buffer_clear_pair(base, ctx.r21.u32, false);
      Leave(__restgprlr_21, 208);
      return;
    }
    ctx.r3.u64 = 80;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0EF14);
    ctx.r31.u64 = 0;
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      Call(ProcessAndProcessAndProcess1985_82C0D738, 0x82C0EF24);
      ctx.r24.u64 = ctx.r3.u64;
    } else {
      ctx.r24.u64 = 0;
    }
    ctx.r29.u64 = ctx.r24.u64 + 72;
    AddReference(ctx.r25.u64, 108, ctx.r27, 0x82C0EF50);
    ReleaseReference(Field(ctx.r29.u32, 4), 0x82C0EF6C);
    fable2_ui_text_lifetime_attach_event(base, ctx.r29.u32, ctx.r25.u32, ctx.r27.u32);
    ctx.r6.u64 = ctx.r1.u64 + 84;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    ctx.r4.u64 = ctx.r26.u64;
    Set(ctx.r1.u32, 88, 0);
    ctx.r3.u64 = ctx.r23.u64;
    Set(ctx.r1.u32, 84, 0);
    Call(ProcessAndProcessAndProcess1987_82C0DEA8, 0x82C0EF90);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r24.u64;
    ctx.r6.u64 = Field(ctx.r1.u32, 84);
    ctx.r5.u64 = Field(ctx.r1.u32, 88);
    Call(ProcessAndProcessAndProcess1986_82C0D8B8, 0x82C0EFA4);
    Measure(ctx.r30.u64, ctx.r23.u32, 0x82C0EFB4);
    ctx.r3.u64 = Field(ctx.r24.u32, 28);
    ctx.r5.u64 = 0;
    Invoke(12, 0x82C0EFCC);
    ctx.r4.u64 = ctx.r22.u64;
    ctx.r3.u64 = ctx.r24.u64 + 68;
    Call(CopyAssign_RefCounted2_82265160, 0x82C0EFD8);
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r3.u64 = ctx.r23.u64 + 20;
    Call(ProcessAndProcessAndProcess1983_82C0B850, 0x82C0EFE4);
    ctx.r11.s64 = kDescriptors;
    ctx.r5.u64 = ctx.r1.u64 + 92;
    ctx.r25.s64 = fable2_ui_text_assembly_event(
        base, ctx.r5.u32, ctx.r23.u32, ctx.r30.u32, ctx.r28.u32, 1);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = Field(ctx.r23.u32, 4);
    Call(ProcessAndProcessAndProcess1992_82C175E8, 0x82C0F010);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r27.u64 = 0;
    Compare(ctx.r26.u32);
    while (!ctx.cr6.eq) {
      AddRendererOption();
      ++ctx.r27.u64;
      ctx.cr6.compare<uint32_t>(ctx.r27.u32, ctx.r26.u32, ctx.xer);
      if (!ctx.cr6.lt) break;
    }
    ctx.xer.ca = ctx.r24.u32 > UINT32_MAX - 44u;
    ctx.r30.u64 = ctx.r24.u64 + 44;
    ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    fable2_ui_text_buffer_clear_pair(base, ctx.r21.u32, false);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Invoke(0, 0x82C0F174);
    }
    ReleaseReference(Field(ctx.r21.u32, 4), 0x82C0F190);
    fable2_ui_text_lifetime_attach_event(base, ctx.r21.u32, ctx.r24.u32, ctx.r30.u32);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Set(ctx.r1.u32, 96, ctx.r25.u32);
    Call(StoreDescriptor_Thunk_82C00008, 0x82C0F1A4);
    ctx.r3.u64 = ctx.r21.u64;
    Leave(__restgprlr_21, 208);
  }

  bool ResolveEventStyle() const {
    ctx.r11.u64 = Field(ctx.r28.u32, 4);
    Compare(ctx.r11.u32);
    if (ctx.cr6.eq) return false;
    ctx.r10.u64 = Field(ctx.r11.u32, 76);
    Compare(ctx.r10.u32);
    if (ctx.cr6.eq) return false;
    ctx.r25.u64 = Field(ctx.r29.u32, 16);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r11.u64 + 52;
    Set(ctx.r1.u32, 80, ctx.r25.u32);
    Call(ProcessAndProcessAndProcess1984_82C0CC38, 0x82C0F9E4);
    ctx.r30.u64 = ctx.r3.u64;
    Compare(ctx.r30.u32);
    return !ctx.cr6.eq;
  }

  void BuildRenderer() const {
    Enter(__savegprlr_25, 0x82C0F9A0, 192);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    ctx.r29.u64 = ctx.r7.u64;
    if (!ResolveEventStyle()) {
      ctx.r11.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      fable2_ui_text_buffer_clear_pair(base, ctx.r31.u32, true);
      Leave(__restgprlr_25, 192);
      return;
    }
    ctx.r6.u64 = ctx.r26.u64;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess1988_82C0E010, 0x82C0FA04);
    ctx.r3.u64 = Field(ctx.r30.u32, 4);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r1.u64 + 96;
    Invoke(24, 0x82C0FA20);
    ctx.r29.u64 = ctx.r3.u64;
    Compare(ctx.r29.u32);
    uint32_t release = 0x82C0FA40;
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 0;
      fable2_ui_text_buffer_clear_pair(base, ctx.r31.u32, false);
    } else {
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(ConstructAndIncrementCounter_82BFF710, 0x82C0FA54);
      ctx.r3.u64 = Field(ctx.r30.u32, 4);
      Invoke(4, 0x82C0FA68);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C0FA74);
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(ProcessAndProcessAndProcess1068_82BFFA40, 0x82C0FA7C);
      ctx.r8.u64 = ctx.r3.u64;
      ctx.r7.u64 = ctx.r27.u64;
      ctx.r9.u64 = Field(ctx.r1.u32, 104);
      ctx.r6.u64 = ctx.r25.u64;
      ctx.r4.u64 = Field(ctx.r1.u32, 100);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1990_82C0EEC8, 0x82C0FA9C);
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(DestructAndSetDescriptor_82BFF750, 0x82C0FAA4);
      release = 0x82C0FAAC;
    }
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess1989_82C0E098, release);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_25, 192);
  }

  bool HasOptionRecord() const {
    ctx.r11.u64 = Field(ctx.r28.u32, 4);
    Compare(ctx.r29.u32);
    if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r28.u32, ctx.xer);
    if (!ctx.cr6.eq || !ctx.r29.u32) ppc_trap(ctx, base, 22);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    Compare(ctx.r29.u32);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = Field(ctx.r29.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    return true;
  }

  bool FindOption() const {
    ctx.r11.u64 = Field(ctx.r30.u32, 16);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r31.u64 = Field(ctx.r11.u32, 4);
    ctx.r3.u64 = ctx.r31.u64;
    Call(BinarySearch_82C0BC08, 0x82C10520);
    const auto result = fable2_ui_text_assembly_result(base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r9.u64 = result.status;
    Compare(result.status);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r31.u32, 0);
      ctx.r10.u64 = result.offset;
      ctx.r31.u64 = result.record;
      Compare(result.record);
      if (!ctx.cr6.eq) return true;
    }
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ProcessAndValidateAndProcess3_8273F9D8, 0x82C10548);
    ctx.r30.u64 = Field(ctx.r1.u32, 92);
    ctx.r29.u64 = Field(ctx.r1.u32, 88);
    return false;
  }

  void ApplyDefaults() const {
    ctx.r3.u64 = ctx.r27.u64;
    ctx.r5.u64 = Field(ctx.r31.u32, 4);
    ctx.r4.u64 = Field(ctx.r30.u32, 12);
    Call(ProcessAndProcessAndProcess1981_82BFC7F8, 0x82C10590);
    constexpr std::array<PPCFunc*, 4> setters{ProcessAndProcessAndProcess2194_82BFC810,
        ProcessAndProcessAndProcess2468_82BFC8A0, ProcessAndProcessAndProcess2469_82BFC8B8,
        ProcessAndProcessAndProcess2195_82BFC8D0};
    constexpr std::array<uint32_t, 4> masks{8, 0x200, 0x400, 0x1000};
    for (uint32_t property = 0; property < setters.size(); ++property) {
      ctx.r11.u64 = ctx.r26.u32 & masks[property];
      Compare(ctx.r11.u32);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r27.u64;
        ctx.r4.u64 = property == 3 ? REX_LOAD_U16(ctx.r31.u32 + 8)
                                  : REX_LOAD_U8(ctx.r31.u32 + 12 + property);
        Call(setters[property], 0x82C105A8 + property * 0x18);
      }
    }
  }

  void ApplyTextOptions() const {
    Enter(__savegprlr_26, 0x82C104A0, 160);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r28.u64;
    const auto cursor = fable2_ui_text_registry_begin(base, ctx.r28.u32, ctx.r1.u32 + 88, false);
    ctx.r11.u64 = cursor.head;
    ctx.r10.u64 = Field(ctx.r27.u32, 8);
    ctx.r26.u64 = Field(ctx.r27.u32, 0);
    ctx.r30.u64 = cursor.node;
    Set(ctx.r1.u32, 84, ctx.r10.u32);
    bool applied = false;
    while (HasOptionRecord()) {
      if (!FindOption()) continue;
      const auto defaults = fable2_ui_text_assembly_default_status(base, ctx.r31.u32);
      ctx.r11.u64 = defaults.available;
      Compare(defaults.available);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = defaults.retained;
        ctx.r10.u64 = defaults.capacity;
        ctx.cr6.compare<uint32_t>(defaults.retained, defaults.capacity, ctx.xer);
      }
      if (defaults.used) {
        ctx.r11.u64 = Field(ctx.r29.u32, 4);
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        ApplyDefaults();
        applied = true;
      }
      break;
    }
    ctx.r3.u64 = applied;
    Leave(__restgprlr_26, 160);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                             \
    if (fable2::functrace::enabled()) {                      \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    TextAssemblyCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_CALLEE(symbol, role)
#define UI_HOOK(address, symbol, replacement)
#include "RustUiTextAssembly.inc"
#undef UI_HOOK
#undef UI_CALLEE
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_render_frame) {
  if (fable2::functrace::enabled()) {
    __imp__UIText_FrameRender(ctx, base);
    return;
  }
  TextAssemblyCall{{ctx, base}}.RenderFrame();
}

#endif
