#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <array>
#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiOptionScopes.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(ProcessAndAllocateAndProcess2_82CA3700);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(ConstructAndIncrementCounter_82BFF710);
DECLARE_REX_FUNC(DestructAndSetDescriptor_82BFF750);
DECLARE_REX_FUNC(ProcessElements_Vcall4_82C46C10);
DECLARE_REX_FUNC(FindChainValue_82C469F0);
DECLARE_REX_FUNC(Destruct20ByteNode_82C475D8);
DECLARE_REX_FUNC(Construct20ByteNode_82C474E0);
DECLARE_REX_FUNC(StrCmpIgnoreCase_82CA6320);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1964_82BFF7A0);
DECLARE_REX_FUNC(sub_82BFF7D8);
DECLARE_REX_FUNC(sub_82BFF848);
DECLARE_REX_FUNC(sub_82C02108);
DECLARE_REX_FUNC(ProcessAndWalkTree_82C02478);
DECLARE_REX_FUNC(sub_82C02730);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1916_82C026A8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1915_82C02610);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1908_82C012D0);
DECLARE_REX_FUNC(sub_82C032B0);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess2623_82C00030);
DECLARE_REX_FUNC(Construct104ByteObject_82B48E30);
DECLARE_REX_FUNC(ProcessAndDispatchSubVirtual2_82C021B8);
DECLARE_REX_FUNC(ConstructAndProcessNode_82C02E88);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(VcallTriple_AllSuccess_82C011E8);
DECLARE_REX_FUNC(Compare12ByteStructs_82C00EE0);
DECLARE_REX_FUNC(CompareAndReturnBit2_82C00F38);

namespace {

constexpr int64_t kTables = -2113863680;
constexpr int64_t kWidgets = -2093809664;
struct ScopeLinks { uint32_t scope, current, tree; };
struct ScopeSelection { uint32_t scope, cached, handle; uint64_t text; };
struct ScopePop {
  uint32_t scope, current, parent, updated_scope, head;
  bool clear_head;
};
struct EntryMember { uint32_t parent, tree; };
struct ScopeTail { uint32_t current, parent, tree; };
struct TextOwner { int64_t descriptor, tree; };
struct ParseReport { uint32_t sink, text, length, line, column; };
struct ScratchRead { uint32_t buffer, table, method; };

enum class ContentProbeStep : uint8_t {
  Size, ReadHeader, CompareName, ConstructReader, DiscoverType,
  MatchPrimaryFormat, MatchSecondaryFormat, ReleasePrimary, ReleaseSecondary, ReleaseUnknown
};
enum class ContentOutputStep : uint8_t {
  Probe, ReadOriginal, WriteOriginal, ReleaseOriginal, ReleaseOriginalFailed,
  OpenReader, DiscoverType, ValidateType, QueryEncodedSize, QueryDecodedSize, ReadEncoded,
  Decode, WriteDecoded, CloseWithoutReader, CloseUnexpectedType, CloseMissingSize,
  CloseReadFailed, CloseDecodeFailed, CloseWriteFailed, CloseSucceeded
};

using ContentProbeCallback = uint8_t (*)(void*, ContentProbeStep);
using ContentOutputCallback = uint8_t (*)(void*, ContentOutputStep);
using RegisterModuleCallback = bool (*)(void*, uint32_t, uint32_t, uint32_t);

extern "C" {
uint32_t fable2_ui_content_probe(void*, ContentProbeCallback);
bool fable2_ui_content_output(void*, ContentOutputCallback);
void fable2_ui_content_probe_header(uint8_t*, uint32_t);
void fable2_ui_content_probe_read_view(uint8_t*, uint32_t);
void fable2_ui_content_probe_type(uint8_t*, uint32_t);
void fable2_ui_content_buffer_view(uint8_t*, uint32_t, uint32_t);
void fable2_ui_register_modules(void*, RegisterModuleCallback);
uint64_t fable2_ui_scope_member(uint8_t*, uint64_t, uint32_t);
ScopeLinks fable2_ui_scope_links(uint8_t*, uint32_t, bool);
ScopeSelection fable2_ui_scope_cached(uint8_t*, uint32_t, bool);
uint32_t fable2_ui_scope_select(uint8_t*, uint32_t, uint32_t);
ScopePop fable2_ui_scope_pop(uint8_t*, uint32_t, uint32_t);
EntryMember fable2_ui_scope_parent(uint8_t*, uint32_t);
int64_t fable2_ui_scope_table(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_scope_reset_record(uint8_t*, uint32_t);
ScopeTail fable2_ui_scope_append(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint8_t fable2_ui_scope_allow_nonempty(uint8_t*, uint32_t);
TextOwner fable2_ui_scope_initialize_widget(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_scope_initialize_scratch(uint8_t*);
uint32_t fable2_ui_scope_terminate_scratch(uint8_t*, uint32_t);
int64_t fable2_ui_scope_initialize_record(uint8_t*, uint32_t);
ParseReport fable2_ui_scope_parse_report(uint8_t*, uint32_t, uint32_t);
ScratchRead fable2_ui_scope_read_scratch(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
int64_t fable2_ui_option_tree_set_table(uint8_t*, uint32_t, uint32_t);
}

struct ScopeCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t record, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, record, offset);
  }

  void Store(uint32_t record, uint32_t offset, uint32_t value) const {
    fable2_ui_font_set_child(base, record, offset, value);
  }

  void Jump(uint32_t target, uint32_t resume) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto call = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = call.table;
    ctx.r10.u64 = call.method;
    Jump(call.method, resume);
  }

  bool ProbeContentSize() const {
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = ctx.r1.u64 + 128;
    ctx.r31.u64 = 0;
    ctx.r10.u64 = Field(ctx.r30.u32, 0);
    fable2_ui_content_probe_header(base, ctx.r1.u32);
    ctx.r9.u64 = Field(ctx.r10.u32, 24);
    Jump(ctx.r9.u32, 0x82C0300C);
    ctx.cr6.compare<uint64_t>(ctx.r3.u64, 16, ctx.xer);
    return !ctx.cr6.lt;
  }

  bool ReadContentHeader() const {
    ctx.r11.u64 = Field(ctx.r30.u32, 0);
    ctx.r10.u64 = ctx.r1.u64 + 128;
    ctx.r7.u64 = 0;
    fable2_ui_content_probe_read_view(base, ctx.r1.u32);
    ctx.r6.u64 = 16;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r1.u64 + 96;
    ctx.r9.u64 = Field(ctx.r11.u32, 12);
    ctx.r3.u64 = ctx.r30.u64;
    Jump(ctx.r9.u32, 0x82C03044);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.lt;
  }

  bool MatchContentName() const {
    ctx.r11.s64 = -2113863680;
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r11.u64 - 22408;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ConstructRefCounted_8222CF18, 0x82C03060);
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r1.u64 + 128;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ConstructRefCounted_8222CF18, 0x82C03070);
    ctx.r11.u64 = Field(ctx.r1.u32, 88);
    ctx.r6.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r6.u64 = Field(ctx.r11.u32, 4);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 92;
    Call(ProcessAtomicIncrement_821E3950, 0x82C03094);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(CopyAssign_RefCounted2_82265160, 0x82C030A0);
    ctx.r3.u64 = ctx.r1.u64 + 92;
    Call(DestructRefCounted_82214F08, 0x82C030A8);
    ctx.r11.s64 = -2113339392;
    ctx.r3.u64 = ctx.r11.u64 + 63;
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r11.u64 = Field(ctx.r1.u32, 80);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r4.u64 = Field(ctx.r11.u32, 0);
    ctx.r11.u64 = Field(ctx.r1.u32, 88);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r3.u64 = Field(ctx.r11.u32, 0);
    Call(StrCmpIgnoreCase_82CA6320, 0x82C030D8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    const bool matched = ctx.cr6.eq;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, matched ? 0x82C030E8 : 0x82C030FC);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(DestructRefCounted_82214F08, matched ? 0x82C030F0 : 0x82C03104);
    return matched;
  }

  bool ConstructContentReader() const {
    ctx.r6.u64 = 65536;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 84;
    Call(Construct104ByteObject_82B48E30, 0x82C03118);
    ctx.r4.u64 = Field(ctx.r1.u32, 84);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool DiscoverContentType() const {
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + 160;
    Call(ConstructAndProcessNode_82C02E88, 0x82C03130);
    ctx.r10.u64 = ctx.r1.u64 + 112;
    ctx.r9.s64 = -2113929216;
    ctx.r11.u64 = 589496320 | 8995;
    ctx.r5.u64 = ctx.r1.u64 + 112;
    fable2_ui_content_probe_type(base, ctx.r5.u32);
    ctx.r4.u64 = ctx.r9.u64 + 3224;
    ctx.r3.u64 = ctx.r1.u64 + 160;
    Call(ProcessAndDispatchSubVirtual2_82C021B8, 0x82C03160);
    ctx.r8.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool MatchContentType(bool primary) const {
    ctx.r11.s64 = -2093809664;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    ctx.r4.u64 = ctx.r11.u64 + (primary ? 19064 : 19080);
    Call(Compare12ByteStructs_82C00EE0, primary ? 0x82C0317C : 0x82C031C4);
    ctx.r10.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReleaseContentReader(uint32_t destruct_resume, uint32_t release_resume) const {
    ctx.r3.u64 = ctx.r1.u64 + 160;
    Call(DestructAndWalkTree_82C02F68, destruct_resume);
    ctx.r3.u64 = Field(ctx.r1.u32, 84);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 8, release_resume);
  }

  struct ContentCall {
    const ScopeCall& scope;
    std::exception_ptr failure;
  };

  uint8_t ProbeStep(ContentProbeStep step) const {
    switch (step) {
      case ContentProbeStep::Size: return ProbeContentSize();
      case ContentProbeStep::ReadHeader: return ReadContentHeader();
      case ContentProbeStep::CompareName: return MatchContentName();
      case ContentProbeStep::ConstructReader: return ConstructContentReader();
      case ContentProbeStep::DiscoverType: return DiscoverContentType();
      case ContentProbeStep::MatchPrimaryFormat: return MatchContentType(true);
      case ContentProbeStep::MatchSecondaryFormat: return MatchContentType(false);
      case ContentProbeStep::ReleasePrimary: ReleaseContentReader(0x82C03190, 0x82C031AC); break;
      case ContentProbeStep::ReleaseSecondary: ReleaseContentReader(0x82C031D8, 0x82C031F4); break;
      case ContentProbeStep::ReleaseUnknown: ReleaseContentReader(0x82C03204, 0x82C03220); break;
    }
    return 1;
  }

  static uint8_t DispatchProbe(void* opaque, ContentProbeStep step) noexcept {
    auto& call = *static_cast<ContentCall*>(opaque);
    try {
      return call.scope.ProbeStep(step);
    } catch (...) {
      call.failure = std::current_exception();
      return 2;
    }
  }

  void ProbeContent() const {
    EnterInline(224, true);
    ContentCall call{*this, {}};
    const uint32_t type = fable2_ui_content_probe(&call, DispatchProbe);
    if (call.failure) std::rethrow_exception(call.failure);
    ctx.r3.u64 = type;
    LeaveInline(224, true);
  }

  bool ReadOriginalContent() const {
    ctx.r3.u64 = ctx.r30.u64;
    Invoke(ctx.r30.u32, 24, 0x82C03748);
    ctx.r31.u64 = 0;
    ctx.r29.u64 = ctx.r3.u32;
    fable2_ui_content_buffer_view(base, ctx.r1.u32 + 96, 0);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r29.u64;
    Call(sub_82C02108, 0x82C03764);
    ctx.r9.u64 = Field(ctx.r30.u32, 0);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r7.u64 = 0;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r5.u64 = 0;
    ctx.r8.u64 = Field(ctx.r9.u32, 12);
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r30.u64 = Field(ctx.r1.u32, 96);
    fable2_ui_content_buffer_view(base, ctx.r4.u32, ctx.r30.u32);
    Jump(ctx.r8.u32, 0x82C03794);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.lt;
  }

  bool WriteContent(uint32_t local, uint32_t resume, bool transformed) const {
    if (!transformed) ctx.r6.u64 = ctx.r29.u64;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r1.u64 + local;
    fable2_ui_content_buffer_view(base, ctx.r4.u32, ctx.r30.u32);
    ctx.r3.u64 = ctx.r28.u64;
    Invoke(ctx.r28.u32, 20, resume);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.lt;
  }

  bool OpenContentReader() const {
    ctx.r3.u64 = ctx.r1.u64 + 208;
    Call(ProcessAndInitializeWithDescriptors_82B49BF0, 0x82C03410);
    ctx.r6.u64 = 65536;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(Construct104ByteObject_82B48E30, 0x82C03424);
    ctx.r4.u64 = Field(ctx.r1.u32, 80);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool DiscoverConvertedType() const {
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    Call(ConstructAndProcessNode_82C02E88, 0x82C0343C);
    ctx.r9.u64 = ctx.r1.u64 + 192;
    ctx.r11.u64 = 589496320 | 8995;
    ctx.r31.u64 = 0;
    ctx.r10.s64 = -2113929216;
    ctx.r5.u64 = ctx.r1.u64 + 192;
    ctx.r30.u64 = ctx.r10.u64 + 3224;
    fable2_ui_content_probe_type(base, ctx.r9.u32);
    ctx.r3.u64 = ctx.r1.u64 + 144;
    ctx.r4.u64 = ctx.r30.u64;
    Call(ProcessAndDispatchSubVirtual2_82C021B8, 0x82C03474);
    ctx.r8.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool CheckConvertedType() const {
    ctx.r11.s64 = kWidgets;
    ctx.r3.u64 = ctx.r1.u64 + 192;
    ctx.r4.u64 = ctx.r11.u64 + 19080;
    Call(CompareAndReturnBit2_82C00F38, 0x82C03490);
    ctx.r10.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    return ctx.cr6.eq;
  }

  bool ReadContentSize(uint32_t local, uint32_t resume) const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r1.u64 + local;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    Call(VcallTriple_AllSuccess_82C011E8, resume);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool ReadEncodedContent() const {
    ctx.r3.u64 = Field(ctx.r1.u32, 84);
    Call(Allocate_OrDbgBreak_8221F388, 0x82C034DC);
    ctx.r11.u64 = Field(ctx.r1.u32, 80);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r1.u64 + 128;
    fable2_ui_content_buffer_view(base, ctx.r4.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r11.u64;
    ctx.r5.u64 = Field(ctx.r1.u32, 84);
    Invoke(ctx.r3.u32, 12, 0x82C03508);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.lt;
  }

  bool DecodeContent() const {
    ctx.r3.u64 = Field(ctx.r1.u32, 88);
    Call(Allocate_OrDbgBreak_8221F388, 0x82C03560);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r8.u64 = Field(ctx.r1.u32, 88);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r6.u64 = Field(ctx.r1.u32, 84);
    ctx.r4.u64 = ctx.r1.u64 + 208;
    ctx.r3.u64 = ctx.r1.u64 + 176;
    ctx.r7.u64 = ctx.r30.u64;
    Call(ProcessTypeDispatch_82B49D50, 0x82C03580);
    ctx.r6.u64 = Field(ctx.r1.u32, 88);
    ctx.r11.u64 = Field(ctx.r1.u32, 180);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r6.u32, ctx.xer);
    return ctx.cr6.eq;
  }

  void ReleaseContentBuffer(uint64_t allocation, uint32_t resume) const {
    ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(allocation), 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = allocation;
      Call(Free_Thunk_824FE010, resume);
    }
  }

  void CloseContent(uint32_t release_decoded, uint32_t release_encoded, uint32_t close_tree,
                    uint32_t close_reader, uint32_t close_codec) const {
    if (release_decoded) ReleaseContentBuffer(ctx.r30.u64, release_decoded);
    if (release_encoded) ReleaseContentBuffer(ctx.r29.u64, release_encoded);
    if (close_tree) {
      ctx.r3.u64 = ctx.r1.u64 + 144;
      Call(DestructAndWalkTree_82C02F68, close_tree);
      ctx.r3.u64 = Field(ctx.r1.u32, 80);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 8, close_reader);
    }
    ctx.r3.u64 = ctx.r1.u64 + 208;
    Call(ProcessAndDispatchByType_82B49C28, close_codec);
  }

  uint8_t OutputStep(ContentOutputStep step) const {
    switch (step) {
      case ContentOutputStep::Probe:
        Call(ProcessAndQueryConstructTree_82C02FC8, 0x82C033F0);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r3.s32, 2, ctx.xer);
        }
        return ctx.r3.u32 <= 2 ? ctx.r3.u8 : 3;
      case ContentOutputStep::ReadOriginal: return ReadOriginalContent();
      case ContentOutputStep::WriteOriginal: return WriteContent(120, 0x82C037E0, false);
      case ContentOutputStep::ReleaseOriginal: ReleaseContentBuffer(ctx.r30.u64, 0x82C037F8); break;
      case ContentOutputStep::ReleaseOriginalFailed: ReleaseContentBuffer(ctx.r30.u64, 0x82C037AC); break;
      case ContentOutputStep::OpenReader: return OpenContentReader();
      case ContentOutputStep::DiscoverType: return DiscoverConvertedType();
      case ContentOutputStep::ValidateType: return CheckConvertedType();
      case ContentOutputStep::QueryDecodedSize: return ReadContentSize(88, 0x82C034AC);
      case ContentOutputStep::QueryEncodedSize: return ReadContentSize(84, 0x82C034C8);
      case ContentOutputStep::ReadEncoded: return ReadEncodedContent();
      case ContentOutputStep::Decode: return DecodeContent();
      case ContentOutputStep::WriteDecoded: return WriteContent(104, 0x82C0360C, true);
      case ContentOutputStep::CloseWithoutReader: CloseContent(0, 0, 0, 0, 0x82C03728); break;
      case ContentOutputStep::CloseUnexpectedType:
        CloseContent(0, 0, 0x82C03704, 0x82C03720, 0x82C03728);
        break;
      case ContentOutputStep::CloseMissingSize:
        CloseContent(0, 0, 0x82C036CC, 0x82C036E8, 0x82C036F0);
        break;
      case ContentOutputStep::CloseReadFailed:
        CloseContent(0, 0x82C03520, 0x82C03528, 0x82C03544, 0x82C0354C);
        break;
      case ContentOutputStep::CloseDecodeFailed:
        CloseContent(0x82C035A0, 0x82C035B0, 0x82C035B8, 0x82C035D4, 0x82C035DC);
        break;
      case ContentOutputStep::CloseWriteFailed:
        CloseContent(0x82C03624, 0x82C03634, 0x82C0363C, 0x82C03658, 0x82C03660);
        break;
      case ContentOutputStep::CloseSucceeded:
        CloseContent(0x82C0367C, 0x82C0368C, 0x82C03694, 0x82C036B0, 0x82C036B8);
        break;
    }
    return 1;
  }

  static uint8_t DispatchOutput(void* opaque, ContentOutputStep step) noexcept {
    auto& call = *static_cast<ContentCall*>(opaque);
    try {
      return call.scope.OutputStep(step);
    } catch (...) {
      call.failure = std::current_exception();
      return 255;
    }
  }

  void OutputContent() const {
    Enter(__savegprlr_28, 0x82C033E0, 320);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ContentCall call{*this, {}};
    const bool written = fable2_ui_content_output(&call, DispatchOutput);
    if (call.failure) std::rethrow_exception(call.failure);
    ctx.r3.u64 = written;
    Leave(__restgprlr_28, 320);
  }

  static bool RegisterModule(void* opaque, uint32_t index, uint32_t open, uint32_t append) noexcept {
    static constexpr std::array<PPCFunc*, 15> factories{
        sub_82C3BDD0, sub_82C39128, sub_82C34E70, sub_82C32270, sub_82C30DA8,
        sub_82C2FFC0, sub_82C2D680, sub_82C2B0C8, sub_82C296C8, sub_82C28598,
        sub_82C26C50, sub_82C242E8, sub_82C22398, sub_82C1FA90, sub_82C1EAA8,
    };
    auto& call = *static_cast<ContentCall*>(opaque);
    auto& regs = call.scope.ctx;
    try {
      call.scope.Call(factories[index], open);
      regs.r4.u64 = regs.r3.u64;
      regs.r3.u64 = regs.r31.u64;
      call.scope.Call(ProcessAndProcessAndProcess2623_82C00030, append);
      return true;
    } catch (...) {
      call.failure = std::current_exception();
      return false;
    }
  }

  void RegisterModules() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ContentCall call{*this, {}};
    fable2_ui_register_modules(&call, RegisterModule);
    if (call.failure) std::rethrow_exception(call.failure);
    LeaveInline(96, false);
  }

  void FindString() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ConstructRefCounted_8222CF18, 0x82C025C8);
    ctx.r4.u64 = ctx.r31.u64 + 4;
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r4.u64 + 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C025DC);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, 0x82C025E8);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r3.u64 = fable2_ui_scope_member(base, ctx.r31.u32, 4);
    LeaveInline(112, false);
  }

  void FindMember() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
    ctx.r11.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r11.u64;
    ctx.r5.u64 = ctx.r11.u64;
    ctx.r3.u64 += 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C027D4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r3.u64 = fable2_ui_scope_member(base, ctx.r3.u64, 0);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void DestroyRegistry() const {
    Enter(__savegprlr_29, 0x82C02808, 112);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r29.u64 + 4;
    ctx.r3.u64 = ctx.r30.u64;
    Call(FindChainValue_82C469F0, 0x82C0281C);
    while (true) {
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r31.u64 = fable2_ui_scope_member(base, ctx.r3.u32, 0);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1909_82C03240, 0x82C02838);
      ctx.r3.u64 = ctx.r31.u64;
      Call(Free_Thunk_824FE010, 0x82C02840);
      ctx.r3.u64 = ctx.r30.u64;
      Call(FindChainValue_82C469F0, 0x82C02848);
    }
    ctx.r11.s64 = kTables;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.s64 = fable2_ui_option_tree_set_table(base, ctx.r29.u32, 2);
    Call(Destruct20ByteNode_82C475D8, 0x82C02870);
    Leave(__restgprlr_29, 112);
  }

  void ParseFailure() const {
    const auto report = fable2_ui_scope_parse_report(base, ctx.r31.u32, ctx.r1.u32 + 96);
    ctx.r11.u64 = report.sink;
    ctx.cr6.compare<uint32_t>(report.sink, 0, ctx.xer);
    if (report.sink) {
      ctx.r10.u64 = report.length;
      ctx.r9.s64 = kTables;
      ctx.r8.s64 = kTables;
      ctx.r7.s64 = kTables;
      ctx.r4.s64 = kTables - 22684;
      ctx.r30.s64 = kTables - 22688;
      ctx.r29.s64 = kTables - 23472;
      ctx.r3.u64 = Field(ctx.r31.u32, 20);
      ctx.r28.u64 = report.text;
      ctx.r26.u64 = report.column;
      ctx.r25.u64 = report.line;
      Call(sub_82BFF7D8, 0x82C02A48);
      ctx.r4.u64 = ctx.r25.u64;
      Call(sub_82BFF848, 0x82C02A50);
      ctx.r4.u64 = ctx.r29.u64;
      Call(sub_82BFF7D8, 0x82C02A58);
      ctx.r4.u64 = ctx.r26.u64;
      Call(sub_82BFF848, 0x82C02A60);
      ctx.r4.u64 = ctx.r30.u64;
      Call(sub_82BFF7D8, 0x82C02A68);
      ctx.r4.u64 = ctx.r28.u64;
      Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C02A70);
    }
    ctx.r3.u64 = Field(ctx.r31.u32, 36);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(ctx.r3.u32, 16, 0x82C02A90);
    }
    Store(ctx.r31.u32, 36, ctx.r27.u32);
  }

  void OpenText() const {
    Enter(__savegprlr_25, 0x82C02880, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r10.s64 = kTables;
    ctx.r9.s64 = fable2_ui_option_tree_set_table(base, ctx.r31.u32, 0);
    ctx.r11.u64 = ctx.r31.u64 + 4;
    ctx.r8.s64 = fable2_ui_option_tree_set_table(base, ctx.r31.u32, 1);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r3.u64 = ctx.r11.u64 + 4;
    ctx.r30.u64 = ctx.r5.u64;
    Call(Construct20ByteNode_82C474E0, 0x82C028B4);

    const auto owner = fable2_ui_scope_initialize_widget(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r7.s64 = kTables;
    ctx.r6.s64 = kTables;
    ctx.r5.s64 = owner.tree;
    ctx.r4.s64 = owner.descriptor;
    ctx.r27.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64 + 24;
    Call(ConstructAndIncrementCounter_82BFF710, 0x82C028E0);
    ctx.r26.u64 = ctx.r31.u64 + 32;
    ctx.r3.u64 = ctx.r26.u64;
    Call(AtomicIncrement3_821F7798, 0x82C028EC);
    ctx.r3.u64 = ctx.r29.u64;
    Invoke(ctx.r29.u32, 28, 0x82C02900);

    ctx.r10.s64 = kWidgets;
    ctx.r28.u64 = ctx.r3.u32;
    ctx.r30.s64 = kWidgets + 19052;
    ctx.r11.u64 = fable2_ui_scope_initialize_scratch(base);
    ctx.r9.u64 = ctx.r11.u32 & 1;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r9.u64 = ctx.r27.u64;
      ctx.r8.u64 = ctx.r27.u64;
      ctx.r11.s64 = -2094333952;
      ctx.r3.s64 = ctx.r11.s64 - 800;
      Call(ProcessAndAllocateAndProcess2_82CA3700, 0x82C02944);
    }
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r28.u64 + 1;
    Call(sub_82C02108, 0x82C02950);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r29.u64;
    Invoke(ctx.r29.u32, 20, 0x82C0296C);

    const auto source = fable2_ui_scope_read_scratch(base, ctx.r29.u32, ctx.r1.u32 + 88);
    ctx.r11.u64 = source.buffer;
    ctx.r9.u64 = source.table;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r1.u64 + 88;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r8.u64 = source.method;
    Jump(source.method, 0x82C02994);
    ctx.r11.u64 = fable2_ui_scope_terminate_scratch(base, ctx.r28.u32);
    ctx.r3.u64 = ctx.r26.u64;
    ctx.r4.u64 = Field(ctx.r30.u32, 0);
    Call(Construct16Byte_82275368, 0x82C029A8);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(AtomicIncrement3_821F7798, 0x82C029B0);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(sub_82C476E8, 0x82C029BC);

    ctx.r3.u64 = 12;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C029C4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kTables;
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r10.s64 = fable2_ui_scope_initialize_record(base, ctx.r3.u32);
    } else {
      ctx.r4.u64 = ctx.r27.u64;
    }
    Store(ctx.r31.u32, 36, ctx.r4.u32);
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82C48210, 0x82C029FC);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    const bool parsed = !ctx.cr6.eq;
    if (parsed) {
      ctx.r11.u64 = Field(ctx.r31.u32, 36);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) Store(ctx.r11.u32, 8, ctx.r27.u32);
    } else {
      ParseFailure();
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, parsed ? 0x82C02AC0 : 0x82C02A9C);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_25, 176);
  }

  void DestroyText() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r3.u64 = Field(ctx.r31.u32, 36);
    ctx.r10.s64 = fable2_ui_scope_table(base, ctx.r31.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(ctx.r3.u32, 16, 0x82C02B60);
      ctx.r9.u64 = 0;
      Store(ctx.r31.u32, 36, 0);
    }
    ctx.r3.u64 = ctx.r31.u64 + 32;
    Call(DestructRefCounted_82214F08, 0x82C02B70);
    ctx.r3.u64 = ctx.r31.u64 + 24;
    Call(DestructAndSetDescriptor_82BFF750, 0x82C02B78);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndWalkTree_82C02478, 0x82C02B80);
    LeaveInline(96, false);
  }

  void CountNamed() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto links = fable2_ui_scope_links(base, ctx.r31.u32, false);
    ctx.r11.u64 = links.scope == 0 ? 0 : links.current == 0 ? 0 : links.tree;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ConstructRefCounted_8222CF18, 0x82C02BDC);
      const auto active = fable2_ui_scope_links(base, ctx.r31.u32, true);
      ctx.r11.u64 = active.scope;
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r10.u64 = active.current;
      ctx.r3.u64 = active.tree;
      Call(sub_82C02730, 0x82C02BF0);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(DestructRefCounted_82214F08, 0x82C02BFC);
      ctx.r3.u64 = ctx.r31.u64;
    } else {
      ctx.r3.u64 = 0;
    }
    LeaveInline(112, false);
  }

  bool ErrorSink(uint32_t widget) const {
    ctx.r11.u64 = Field(widget, 20);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReportNamed(uint64_t widget, uint32_t resume, PPCRegister& method) const {
    const auto call = fable2::ui::fable2_ui_text_widget_method(base, static_cast<uint32_t>(widget), 64);
    ctx.r11.u64 = call.table;
    ctx.r3.u64 = widget;
    method.u64 = call.method;
    Jump(call.method, resume);
  }

  void ReportLookup(uint32_t resume, uint64_t prefix, uint64_t name, uint64_t suffix) const {
    ctx.r4.u64 = prefix;
    Call(sub_82BFF7D8, resume);
    ctx.r4.u64 = name;
    Call(sub_82BFF7D8, resume + 8);
    ctx.r4.u64 = suffix;
    Call(sub_82BFF7D8, resume + 16);
  }

  bool SelectCached() const {
    const auto selection = fable2_ui_scope_cached(base, ctx.r31.u32, true);
    ctx.r11.u64 = selection.cached;
    ctx.cr6.compare<uint32_t>(selection.cached, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = selection.handle;
      ctx.cr6.compare<uint32_t>(selection.handle, 0, ctx.xer);
      if (ctx.cr6.eq) ctx.r11.s64 = -2113339392;
      ctx.r3.u64 = selection.text;
      ctx.r4.u64 = ctx.r29.u64;
      Call(StrCmpIgnoreCase_82CA6320, 0x82C02C8C);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        const auto current = fable2_ui_scope_cached(base, ctx.r31.u32, false);
        ctx.r10.u64 = current.cached;
        ctx.r11.u64 = fable2_ui_scope_select(base, ctx.r31.u32, current.cached);
        return true;
      }
    }
    const auto current = fable2_ui_scope_cached(base, ctx.r31.u32, false);
    ctx.r30.u64 = current.cached;
    ctx.r11.u64 = Field(ctx.r31.u32, 20);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    const bool cached = !ctx.cr6.eq;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    if (cached) {
      ctx.r10.s64 = -2113011712;
      ctx.r9.s64 = kTables;
      ctx.r8.s64 = kTables;
      ctx.r28.s64 = ctx.r10.s64 - 12820;
      ctx.r27.s64 = kTables - 22532;
      ctx.r26.s64 = kTables - 22508;
      ReportNamed(ctx.r31.u64, 0x82C02D10, ctx.r7);
      ReportLookup(0x82C02D18, ctx.r26.u64, ctx.r29.u64, ctx.r27.u64);
      ctx.r4.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C02D30);
      ctx.r4.u64 = ctx.r28.u64;
      Call(sub_82BFF7D8, 0x82C02D38);
    } else {
      ctx.r10.s64 = -2113273856;
      ctx.r9.s64 = kTables;
      ctx.r30.s64 = ctx.r10.s64 + 31240;
      ctx.r28.s64 = kTables - 22508;
      ReportNamed(ctx.r31.u64, 0x82C02E64, ctx.r8);
      ReportLookup(0x82C02E6C, ctx.r28.u64, ctx.r29.u64, ctx.r30.u64);
    }
    return false;
  }

  bool SelectChild(uint32_t tree) const {
    ctx.r11.u64 = tree;
    ctx.cr6.compare<uint32_t>(tree, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r11.u64 + 4;
      Call(FindChainValue_82C469F0, 0x82C02D58);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_scope_member(base, ctx.r3.u32, 0);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) return SelectChildWithEntries();
      }
    }
    if (ErrorSink(ctx.r31.u32)) {
      ctx.r10.s64 = kTables;
      ctx.r9.s64 = kTables;
      ctx.r30.s64 = kTables - 22600;
      ctx.r28.s64 = kTables - 22584;
      ReportNamed(ctx.r31.u64, 0x82C02E64, ctx.r8);
      ReportLookup(0x82C02E6C, ctx.r28.u64, ctx.r29.u64, ctx.r30.u64);
    }
    return false;
  }

  bool SelectChildWithEntries() const {
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ConstructRefCounted_8222CF18, 0x82C02D7C);
    const auto active = fable2_ui_scope_links(base, ctx.r31.u32, true);
    ctx.r11.u64 = active.scope;
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r10.u64 = active.current;
    ctx.r3.u64 = active.tree;
    Call(ProcessAndProcessAndProcess1880_82C027B0, 0x82C02D90);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, 0x82C02D9C);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_scope_select(base, ctx.r31.u32, ctx.r30.u32);
      return true;
    }
    if (ErrorSink(ctx.r31.u32)) {
      const auto now = fable2_ui_scope_links(base, ctx.r31.u32, true);
      ctx.r10.u64 = now.current;
      ctx.r11.u64 = now.tree;
      ctx.r3.u64 = ctx.r11.u64 + 4;
      Call(FindChainValue_82C469F0, 0x82C02DC4);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.r30.u64 = fable2_ui_scope_member(base, ctx.r3.u32, 0);
      ctx.r10.s64 = kTables;
      ctx.r9.s64 = kTables;
      ctx.r28.s64 = kTables - 22560;
      ctx.r27.s64 = kTables - 22584;
      ReportNamed(ctx.r31.u64, 0x82C02DF4, ctx.r8);
      ReportLookup(0x82C02DFC, ctx.r27.u64, ctx.r29.u64, ctx.r28.u64);
      ctx.r4.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C02E14);
    }
    return false;
  }

  void SelectNamed() const {
    Enter(__savegprlr_26, 0x82C02C38, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    const auto links = fable2_ui_scope_links(base, ctx.r31.u32, false);
    ctx.r11.u64 = links.scope;
    ctx.cr6.compare<uint32_t>(links.scope, 0, ctx.xer);
    bool success = false;
    if (links.scope != 0) {
      ctx.r10.u64 = links.current;
      ctx.cr6.compare<uint32_t>(links.current, 0, ctx.xer);
      success = links.current == 0 ? SelectCached() : SelectChild(links.tree);
    }
    ctx.r3.u64 = success;
    Leave(__restgprlr_26, 144);
  }

  void DestroyOwner(bool deleting) const {
    const uint32_t frame = deleting ? 112 : 96;
    EnterInline(frame, deleting);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r3.u64 = ctx.r31.u64 + 20;
    if (deleting) ctx.r30.u64 = ctx.r4.u64;
    ctx.r10.s64 = fable2_ui_scope_table(base, ctx.r31.u32, 1);
    Call(DestructAndSetDescriptor_82BFF750, deleting ? 0x82C03380 : 0x82C02F90);
    ctx.r3.u64 = Field(ctx.r31.u32, 16);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 8, deleting ? 0x82C0339C : 0x82C02FAC);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndWalkTree_82C02478, deleting ? 0x82C033A4 : 0x82C02FB4);
    if (deleting) {
      ctx.r11.u64 = ctx.r30.u32 & 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        Call(Free_Thunk_824FE010, 0x82C033B8);
        ctx.r3.u64 = ctx.r31.u64;
      }
    }
    LeaveInline(frame, deleting);
  }

  void DestroyValue() const {
    Enter(__savegprlr_29, 0x82C03248, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = 0;
    ctx.r30.u64 = Field(ctx.r31.u32, 32);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82C02800, 0x82C03268);
      ctx.r3.u64 = ctx.r30.u64;
      Call(Free_Thunk_824FE010, 0x82C03270);
      Store(ctx.r31.u32, 32, ctx.r29.u32);
    }
    const auto parent = fable2_ui_scope_parent(base, ctx.r31.u32);
    ctx.r11.u64 = parent.parent;
    ctx.cr6.compare<uint32_t>(parent.parent, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = parent.tree;
      Call(ProcessAndProcessAndProcess1916_82C026A8, 0x82C0328C);
      Store(ctx.r31.u32, 12, ctx.r29.u32);
    }
    ctx.r3.u64 = ctx.r31.u64 + 8;
    Call(DestructRefCounted_82214F08, 0x82C03298);
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(DestructRefCounted_82214F08, 0x82C032A0);
    ctx.r3.u64 = ctx.r31.u64;
    Call(DestructRefCounted_82214F08, 0x82C032A8);
    Leave(__restgprlr_29, 112);
  }

  void AllocateAndConstruct(uint32_t allocate, uint32_t init, PPCFunc* constructor) const {
    Call(Allocate_OrDbgBreak_8221F388, allocate);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Call(constructor, init);
    else ctx.r3.u64 = 0;
  }

  void AddValue() const {
    Enter(__savegprlr_28, 0x82C03810, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r3.u64 = 36;
    ctx.r11.u64 = Field(ctx.r31.u32, 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    const bool first = ctx.cr6.eq;
    AllocateAndConstruct(first ? 0x82C03834 : 0x82C03870, first ? 0x82C03840 : 0x82C0387C,
                         ProcessAndProcessAndProcess1908_82C012D0);
    if (first) Store(ctx.r31.u32, 4, ctx.r3.u32);
    else ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r29.u64;
    Call(Construct16Byte_82275368, first ? 0x82C03854 : 0x82C03894);
    const auto tail = fable2_ui_scope_append(base, ctx.r31.u32, ctx.r30.u32, ctx.r28.u32, first);
    ctx.r11.u64 = tail.current;
    ctx.r10.u64 = tail.parent;
    if (!first) {
      ctx.r9.u64 = tail.tree;
      ctx.cr6.compare<uint32_t>(tail.tree, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = 12;
        AllocateAndConstruct(0x82C038B8, 0x82C038C4, sub_82C032B0);
        ctx.r11.u64 = Field(ctx.r31.u32, 8);
        Store(ctx.r11.u32, 32, ctx.r3.u32);
      }
      ctx.r11.u64 = Field(ctx.r31.u32, 8);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = Field(ctx.r11.u32, 32);
      Call(ProcessAndProcessAndProcess1915_82C02610, 0x82C038E4);
      Store(ctx.r31.u32, 8, ctx.r30.u32);
    }
    Leave(__restgprlr_28, 128);
  }

  bool HasChildren(uint32_t tree) const {
    ctx.r11.u64 = fable2_ui_scope_allow_nonempty(base, ctx.r30.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return false;
    ctx.r11.u64 = tree;
    ctx.cr6.compare<uint32_t>(tree, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r3.u64 = uint64_t(tree) + 4;
    Call(FindChainValue_82C469F0, 0x82C03970);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = fable2_ui_scope_member(base, ctx.r3.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReportNonempty() const {
    if (!ErrorSink(ctx.r30.u32)) return;
    ctx.r11.u64 = Field(ctx.r31.u32, 32);
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Call(FindChainValue_82C469F0, 0x82C0399C);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r31.u64 = fable2_ui_scope_member(base, ctx.r3.u32, 0);
    ctx.r10.s64 = -2113011712;
    ctx.r9.s64 = kTables;
    ctx.r29.s64 = ctx.r10.s64 - 12820;
    ctx.r28.s64 = kTables - 22400;
    ReportNamed(ctx.r30.u64, 0x82C039D0, ctx.r8);
    ctx.r4.u64 = ctx.r28.u64;
    Call(sub_82BFF7D8, 0x82C039D8);
    ctx.r4.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1964_82BFF7A0, 0x82C039E0);
    ctx.r4.u64 = ctx.r29.u64;
    Call(sub_82BFF7D8, 0x82C039E8);
  }

  void PopValue() const {
    Enter(__savegprlr_28, 0x82C038F8, 128);
    ctx.r30.u64 = ctx.r3.u64;
    const auto links = fable2_ui_scope_links(base, ctx.r30.u32, false);
    ctx.r11.u64 = links.scope;
    ctx.cr6.compare<uint32_t>(links.scope, 0, ctx.xer);
    bool success = false;
    if (links.scope != 0) {
      ctx.r31.u64 = links.current;
      ctx.cr6.compare<uint32_t>(links.current, 0, ctx.xer);
      if (ctx.cr6.eq) {
        if (ErrorSink(ctx.r30.u32)) {
          ctx.r10.s64 = kTables;
          ctx.r31.s64 = kTables - 23532;
          ReportNamed(ctx.r30.u64, 0x82C0393C, ctx.r9);
          ctx.r4.u64 = ctx.r31.u64;
          Call(sub_82BFF7D8, 0x82C03944);
        }
      } else if (HasChildren(links.tree)) {
        ReportNonempty();
      } else {
        const auto pop = fable2_ui_scope_pop(base, ctx.r30.u32, ctx.r31.u32);
        ctx.r11.u64 = pop.clear_head ? pop.updated_scope : pop.scope;
        ctx.r10.u64 = pop.clear_head ? 0 : pop.current;
        ctx.r9.u64 = pop.parent;
        ctx.r8.u64 = pop.updated_scope;
        ctx.r7.u64 = pop.head;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndProcessAndProcess1909_82C03240, 0x82C03A30);
          ctx.r3.u64 = ctx.r31.u64;
          Call(Free_Thunk_824FE010, 0x82C03A38);
        }
        success = true;
      }
    }
    ctx.r3.u64 = success;
    Leave(__restgprlr_28, 128);
  }

  void DestroyScope() const {
    Enter(__savegprlr_28, 0x82C03A50, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTables;
    ctx.r29.u64 = 0;
    ctx.r10.s64 = kTables - 23424;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r30.u64 = fable2_ui_scope_reset_record(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1909_82C03240, 0x82C03A84);
      ctx.r3.u64 = ctx.r30.u64;
      Call(Free_Thunk_824FE010, 0x82C03A8C);
      Store(ctx.r31.u32, 4, ctx.r29.u32);
    }
    ctx.r11.s64 = kTables;
    ctx.r10.u64 = ctx.r28.u32 & 1;
    ctx.r9.s64 = fable2_ui_scope_table(base, ctx.r31.u32, 2);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (!ctx.cr6.eq) {
      Call(Free_Thunk_824FE010, 0x82C03AB0);
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_28, 128);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)       \
  extern "C" REX_FUNC(symbol) {                          \
    if (fable2::functrace::enabled()) {                   \
      __imp__##symbol(ctx, base);                         \
      return;                                            \
    }                                                    \
    ScopeCall{{ctx, base}}.operation(__VA_ARGS__);        \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiOptionScopes.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
