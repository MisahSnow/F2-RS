#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include <array>
#include <bit>

#define UI_CALLEE(...)
#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiStreamSections.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
#define UI_ENTRY(...)
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiStreamSections.inc"
#undef UI_CALLEE
#undef UI_ENTRY
DECLARE_REX_FUNC(__savegprlr_14);
DECLARE_REX_FUNC(__restgprlr_14);
DECLARE_REX_FUNC(ConstructAndAppend68Byte_82BAD0A8);
DECLARE_REX_FUNC(ConstructNode32_82BACFB0);
DECLARE_REX_FUNC(FloatToIntProcess_82284810);
DECLARE_REX_FUNC(GrowRegion_823F9AE0);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(HashCstring_82188CF0);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess77_82BC2DA0);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess76_82BC2860);

DECLARE_REX_FUNC(ProcessAndClearIndexedRegion_82BBF648);
DECLARE_REX_FUNC(ProcessFloatToInt_82BAE368);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);

namespace {
constexpr int64_t kStreamMessages = -2112880640;
constexpr int64_t kReportFunction = -2093940736;
constexpr int64_t kBindingGlobals = -2092171264;

struct StreamEventRow { uint64_t address; uint32_t count, name, start; };
struct StreamEventKey { uint64_t address; uint32_t count, buffer; uint64_t row; uint32_t old_flags; };
struct StreamDefinition { uint32_t count, buffer; uint64_t address; uint32_t next_index; };
struct StreamDefinitionCount { uint32_t entries, previous; uint64_t end; };
struct StreamDefinitionBinding { uint64_t address; uint32_t count, buffer, flags; };
struct StreamBindingTag { uint32_t kind_bits, index_bits, extended_bits, encoded; };
struct StreamNodeBinding { uint32_t flags, slot, step, old_count; uint64_t next; };
struct StreamStorageSize { uint64_t packed, extra, total; };
struct IndexedStreamRecord { uint32_t count, at, name; uint64_t next; };
struct StreamReference { uint32_t count, at; uint64_t next; };

struct NestedStreamCapacity {
  uint32_t node_bytes, doubled_links;
  uint64_t link_units;
  uint32_t link_bytes;
  uint64_t total;
};
struct NestedStreamNode { uint64_t count; uint32_t buffer, offset; uint64_t node; };
struct NestedStreamLink {
  uint64_t count;
  uint32_t doubled, node_bytes, buffer;
  uint64_t link_units, offset, link;
};

extern "C" {
NestedStreamCapacity fable2_ui_set_nested_stream_capacity(uint8_t*, uint32_t, uint32_t, uint32_t);
NestedStreamNode fable2_ui_reserve_nested_stream_node(uint8_t*, uint32_t);
uint8_t fable2_ui_set_nested_stream_node_flag(uint8_t*, uint32_t, uint8_t, uint8_t);
void fable2_ui_set_nested_stream_byte(uint8_t*, uint32_t, uint32_t, uint8_t);
void fable2_ui_link_nested_stream_node(uint8_t*, uint32_t, uint32_t);
NestedStreamLink fable2_ui_append_nested_stream_link(uint8_t*, uint32_t);
StreamEventRow fable2_ui_append_stream_event(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
StreamEventKey fable2_ui_append_stream_event_key(uint8_t*, uint32_t, const double*);
StreamDefinition fable2_ui_begin_stream_definition(uint8_t*, uint32_t, uint32_t, uint32_t);
StreamDefinitionCount fable2_ui_increment_stream_definition(uint8_t*, uint32_t, uint32_t);
StreamDefinitionBinding fable2_ui_append_stream_definition_binding(
    uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_stream_stage_result(uint8_t, uint8_t);
StreamBindingTag fable2_ui_decode_stream_binding_tag(uint32_t);
StreamNodeBinding fable2_ui_attach_stream_node_binding(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
StreamStorageSize fable2_ui_stream_symbol_storage(uint32_t, uint32_t, uint32_t);
void fable2_ui_set_stream_table_field(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_set_stream_byte_order(uint8_t*, uint32_t, uint32_t);
void fable2_ui_set_stream_dimensions(uint8_t*, uint32_t, uint16_t, uint16_t, uint8_t);
void fable2_ui_set_stream_revision(uint8_t*, uint32_t, uint32_t);
IndexedStreamRecord fable2_ui_append_stream_index_group(uint8_t*, uint32_t, uint32_t,
                                                       uint32_t, uint32_t);
StreamReference fable2_ui_append_stream_reference(uint8_t*, uint32_t, uint32_t);
StreamReference fable2_ui_append_stream_binding(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct StreamSections : fable2::ui::GuestFrame {
  uint32_t Local(uint32_t offset) const { return ctx.r1.u32 + offset; }
  uint32_t Word(uint32_t offset) const { return REX_LOAD_U32(Local(offset)); }
  uint32_t Reader(const PPCRegister& owner) const { return REX_LOAD_U32(owner.u32 + 12); }

  void Invoke(uint32_t resume, uint64_t target) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void VCall(uint32_t slot, uint32_t resume, PPCRegister& table, PPCRegister& method) const {
    table.u64 = REX_LOAD_U32(ctx.r3.u32);
    method.u64 = REX_LOAD_U32(table.u32 + slot);
    Invoke(resume, method.u64);
  }

  void Read(uint32_t offset, uint32_t length, uint32_t resume,
            PPCRegister& table, PPCRegister& method) const {
    ctx.r4.u64 = ctx.r1.u64 + offset;
    ctx.r5.u64 = length;
    VCall(4, resume, table, method);
  }

  void Report(uint32_t severity, int64_t text, uint32_t resume, PPCRegister& method) const {
    ctx.r3.u64 = severity;
    ctx.r4.s64 = text;
    method.u64 = REX_LOAD_U32(static_cast<uint32_t>(kReportFunction + 19068));
    Invoke(resume, method.u64);
  }

  void SetField(const PPCRegister& table, uint32_t offset, const PPCRegister& value) const {
    fable2_ui_set_stream_table_field(base, table.u32, offset, value.u32);
  }

  void AllocateTable(uint64_t bytes, uint64_t descriptor, uint64_t file,
                     uint32_t line, uint32_t resume) const {
    Call(GetSingleton_82BA8718, resume);
    ctx.r4.u64 = bytes;
    ctx.r5.u64 = descriptor;
    ctx.r6.u64 = file;
    ctx.r7.u64 = line;
    Call(ProcessIndexedRegion2_82BA8F18, resume + 20);
  }

  void Decrement(PPCRegister& count) const {
    ctx.xer.ca = count.u32 != 0;
    --count.u64;
    ctx.cr0.compare<int32_t>(count.s32, 0, ctx.xer);
  }

  void ReadRecordCounts() const {
    ctx.r3.u64 = Reader(ctx.r31);
    Read(84, 4, 0x82BC1590, ctx.r11, ctx.r10);
    ctx.r26.u64 = 0;
    ctx.r28.u64 = ctx.r31.u64 + 16;
    REX_STORE_U32(Local(80), 0);
    ctx.r29.u64 = 19;
    ctx.r27.u64 = ctx.r28.u64;
    do {
      ctx.r3.u64 = Reader(ctx.r31);
      Read(80, 4, 0x82BC15C0, ctx.r11, ctx.r10);
      ctx.r9.u64 = Word(80);
      Decrement(ctx.r29);
      ctx.r26.u64 += ctx.r3.u64;
      SetField(ctx.r27, 0, ctx.r9);
      ctx.r27.u64 += 4;
    } while (!ctx.cr0.eq);
    ctx.r27.u64 = ctx.r1.u64 + 96;
    ctx.r29.u64 = 6;
    do {
      ctx.r3.u64 = Reader(ctx.r31);
      ctx.r5.u64 = 4;
      ctx.r4.u64 = ctx.r27.u64;
      VCall(4, 0x82BC15FC, ctx.r11, ctx.r10);
      Decrement(ctx.r29);
      ctx.r26.u64 += ctx.r3.u64;
      ctx.r27.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void ReserveSymbols() const {
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r28.u32);
    VCall(120, 0x82BC162C, ctx.r11, ctx.r10);
    ctx.r25.u64 = ctx.r3.u64;
    const auto size =
        fable2_ui_stream_symbol_storage(ctx.r28.u32, ctx.r27.u32, ctx.r29.u32);
    ctx.r10.u64 = size.extra;
    SetField(ctx.r25, 96, ctx.r29);
    SetField(ctx.r25, 88, ctx.r28);
    SetField(ctx.r25, 92, ctx.r27);
    ctx.r9.u64 = size.packed;
    ctx.r8.s64 = ctx.r7.s64 = kStreamMessages;
    ctx.r11.u64 = uint32_t(ctx.r9.u32 * 8);
    ctx.r28.s64 = kStreamMessages - 12608;
    ctx.r27.s64 = kStreamMessages - 12496;
    ctx.r29.u64 = size.total;
    AllocateTable(ctx.r29.u64, ctx.r27.u64, ctx.r28.u64, 87, 0x82BC1664);
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    SetField(ctx.r25, 8, ctx.r6);
    SetField(ctx.r25, 84, ctx.r6);
  }

  void ReserveGroups() const {
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    VCall(124, 0x82BC16A0, ctx.r5, ctx.r4);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r3.s64 = ctx.r10.s64 = kStreamMessages;
    ctx.r11.u64 = uint32_t(ctx.r28.u32 * 2) + ctx.r29.u64;
    SetField(ctx.r27, 16, ctx.r28);
    ctx.r28.s64 = kStreamMessages - 12472;
    SetField(ctx.r27, 20, ctx.r29);
    ctx.r29.s64 = kStreamMessages - 12360;
    ctx.r25.u64 = uint32_t(ctx.r11.u32 * 4);
    AllocateTable(ctx.r25.u64, ctx.r29.u64, ctx.r28.u64, 66, 0x82BC16CC);
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    SetField(ctx.r27, 4, ctx.r9);
    SetField(ctx.r27, 24, ctx.r9);
  }

  void ReserveLookup() const {
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    VCall(60, 0x82BC1704, ctx.r8, ctx.r7);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r6.s64 = ctx.r5.s64 = kStreamMessages;
    ctx.r27.s64 = kStreamMessages - 13592;
    ctx.r25.s64 = kStreamMessages - 13480;
    SetField(ctx.r28, 4, ctx.r29);
    AllocateTable(uint32_t(ctx.r29.u32 * 8), ctx.r25.u64, ctx.r27.u64, 66, 0x82BC1720);
    SetField(ctx.r28, 12, ctx.r3);
  }

  void ReserveEventRows() const {
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    VCall(132, 0x82BC1754, ctx.r4, ctx.r11);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r28.u64 = uint32_t(ctx.r27.u32 * 16);
    ctx.r10.u64 = ctx.r29.u64 + uint32_t(ctx.r29.u32 * 2);
    ctx.r9.s64 = kStreamMessages;
    SetField(ctx.r25, 32, ctx.r29);
    ctx.r11.u64 = uint32_t(ctx.r10.u32 * 8);
    SetField(ctx.r25, 28, ctx.r27);
    ctx.r8.s64 = kStreamMessages;
    ctx.r27.s64 = kStreamMessages - 12024;
    ctx.r24.s64 = kStreamMessages - 11912;
    ctx.r29.u64 = ctx.r11.u64 + ctx.r28.u64;
    AllocateTable(ctx.r29.u64, ctx.r24.u64, ctx.r27.u64, 73, 0x82BC1788);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r7.u64 = ctx.r28.u64 + ctx.r11.u64;
    SetField(ctx.r25, 8, ctx.r11);
    SetField(ctx.r25, 16, ctx.r7);
  }

  void ReserveEventDefinitions() const {
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
    VCall(136, 0x82BC17CC, ctx.r6, ctx.r5);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r4.s64 = ctx.r3.s64 = kStreamMessages;
    ctx.r11.u64 = ctx.r29.u64 + uint32_t(ctx.r29.u32 * 2);
    SetField(ctx.r25, 36, ctx.r28);
    ctx.r11.u64 += ctx.r28.u64;
    SetField(ctx.r25, 40, ctx.r27);
    ctx.r28.s64 = kStreamMessages - 12160;
    SetField(ctx.r25, 44, ctx.r29);
    ctx.r11.u64 += ctx.r27.u64;
    ctx.r29.s64 = kStreamMessages - 12052;
    ctx.r27.u64 = uint32_t(ctx.r11.u32 * 8);
    AllocateTable(ctx.r27.u64, ctx.r29.u64, ctx.r28.u64, 84, 0x82BC1804);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 36);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 40);
    ctx.r11.u64 = uint32_t(ctx.r10.u32 * 8);
    SetField(ctx.r25, 8, ctx.r3);
    ctx.r10.u64 = uint32_t(ctx.r9.u32 * 8);
    ctx.r11.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
    SetField(ctx.r25, 16, ctx.r11);
    SetField(ctx.r25, 24, ctx.r8);
  }

  void ReserveBindings() const {
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
    VCall(140, 0x82BC1854, ctx.r7, ctx.r6);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r5.s64 = ctx.r4.s64 = kStreamMessages;
    ctx.r27.u64 = uint32_t(ctx.r29.u32 * 8);
    ctx.r25.s64 = kStreamMessages - 13312;
    SetField(ctx.r28, 12, ctx.r29);
    ctx.r29.s64 = kStreamMessages - 13196;
    AllocateTable(ctx.r27.u64, ctx.r29.u64, ctx.r25.u64, 63, 0x82BC1874);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    SetField(ctx.r28, 4, ctx.r11);
    SetField(ctx.r28, 16, ctx.r11);
  }

  void ReserveStrings() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 128);
    Invoke(0x82BC18BC, ctx.r9.u64);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r8.s64 = kStreamMessages;
    ctx.r11.u64 = uint32_t(ctx.r31.u32 * 4) + ctx.r30.u64;
    ctx.r7.s64 = kStreamMessages;
    SetField(ctx.r25, 48, ctx.r30);
    ctx.r6.u64 = ctx.r11.u64 + ctx.r29.u64;
    SetField(ctx.r25, 52, ctx.r29);
    ctx.r30.s64 = kStreamMessages - 12328;
    SetField(ctx.r25, 56, ctx.r28);
    ctx.r11.u64 = uint32_t(ctx.r6.u32 * 4);
    SetField(ctx.r25, 44, ctx.r31);
    ctx.r29.s64 = kStreamMessages - 12220;
    SetField(ctx.r25, 60, ctx.r27);
    ctx.r11.u64 += ctx.r28.u64;
    ctx.r5.u64 = ctx.r11.u64 + ctx.r27.u64;
    ctx.r28.u64 = uint32_t(ctx.r5.u32 * 2);
    AllocateTable(ctx.r28.u64, ctx.r29.u64, ctx.r30.u64, 116, 0x82BC1904);
    ctx.r11.u64 = uint32_t(ctx.r31.u32 * 32);
    SetField(ctx.r25, 8, ctx.r3);
    ctx.r4.u64 = ctx.r11.u64 + ctx.r3.u64;
    SetField(ctx.r25, 40, ctx.r4);
  }

  void ReadStorageLayout() const {
    Enter(__savegprlr_24, 0x82BC1568, 208);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ReadRecordCounts();
    ReserveSymbols();
    ReserveGroups();
    ReserveLookup();
    ReserveEventRows();
    ReserveEventDefinitions();
    ReserveBindings();
    ReserveStrings();
    ctx.r3.u64 = Word(84);
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r3.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5968, 0x82BC1950, ctx.r9);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_24, 208);
  }

  uint64_t ParentNode() const {
    ctx.r11.u64 = Word(88);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (ctx.cr6.eq) return 0;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 124);
    ctx.r9.u64 = uint32_t(ctx.r11.u32 * 4);
    return REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
  }

  void ConstructStreamNode(bool expanded) const {
    if (expanded) {
      ctx.r3.u64 = Reader(ctx.r28);
      Read(82, 1, 0x82BC1B08, ctx.r11, ctx.r10);
      ctx.r9.u64 = Reader(ctx.r28);
      ctx.r29.u64 += ctx.r3.u64;
      ctx.r3.u64 = ctx.r9.u64;
      Read(112, 4, 0x82BC1B2C, ctx.r8, ctx.r7);
      ctx.r29.u64 += ctx.r3.u64;
    }
    ctx.r4.u64 = ParentNode();
    ctx.r7.u64 = ctx.r30.u64;
    ctx.r8.u64 = expanded ? Word(112) : REX_LOAD_U8(Local(81));
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = Word(92);
    ctx.r5.u64 = Word(96);
    Call(expanded ? ConstructAndAppend68Byte_82BAD0A8 : ConstructNode32_82BACFB0,
         expanded ? 0x82BC1B68 : 0x82BC1BA4);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r1.u64 + 100;
    REX_STORE_U32(Local(100), ctx.r25.u32);
    ctx.r3.u64 = ctx.r19.u64;
    Call(FloatToIntProcess_82284810, 0x82BC1BB8);
  }

  void ReadNodeRecord() const {
    ctx.r3.u64 = Reader(ctx.r28);
    Read(96, 4, 0x82BC1A44, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r28);
    ctx.r30.u64 = ctx.r3.u64 + ctx.r26.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(88, 4, 0x82BC1A68, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r28);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(92, 4, 0x82BC1A8C, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r28);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(81, 1, 0x82BC1AB0, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r28);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(80, 1, 0x82BC1AD4, ctx.r11, ctx.r10);
    ctx.r11.u64 = REX_LOAD_U8(Local(80));
    ctx.r29.u64 = ctx.r3.u64 + ctx.r30.u64;
    ctx.r9.u64 = ctx.r11.u32 & 4;
    ctx.r30.u64 = ctx.r11.u32 & 1;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ConstructStreamNode(!ctx.cr6.eq);
  }

  void ReadNodeBindingValue() const {
    ctx.r3.u64 = Reader(ctx.r28);
    Read(104, 4, 0x82BC1C08, ctx.r11, ctx.r10);
    ctx.r11.u64 = Word(104);
    ctx.r9.u64 = Reader(ctx.r28);
    ctx.r30.u64 = ctx.r3.u64 + ctx.r26.u64;
    const auto tag = fable2_ui_decode_stream_binding_tag(ctx.r11.u32);
    ctx.r6.u64 = tag.extended_bits;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32);
    ctx.r7.u64 = tag.kind_bits;
    ctx.r5.u64 = 4;
    ctx.r10.u64 = tag.index_bits;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r29.u64 = tag.encoded;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.r3.u64 = ctx.r9.u64;
    Invoke(0x82BC1C4C, ctx.r8.u64);
    ctx.r7.u64 = ctx.r29.u32 & 0x1c;
    ctx.r26.u64 = ctx.r3.u64 + ctx.r30.u64;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 20, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r16.u64;
      ctx.r4.u64 = Word(84);
      VCall(4, 0x82BC1C74, ctx.r11, ctx.r10);
      ctx.r9.u64 = ctx.r3.u64;
      REX_STORE_U32(Local(84), ctx.r9.u32);
    } else {
      ctx.r9.u64 = Word(84);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 - 7424);
    ctx.r30.u64 = ctx.r29.u32 >> 5;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32);
      ctx.r5.u64 = ctx.r15.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.r5.u64 = ctx.r11.u32;
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r20.u64;
      VCall(8, 0x82BC1CC0, ctx.r11, ctx.r10);
      ctx.r9.u64 = Word(84);
    }
  }

  void AttachNodeBinding() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
    const uint32_t interesting = REX_LOAD_U32(ctx.r21.u32 - 7420);
    const auto attached = fable2_ui_attach_stream_node_binding(
        base, ctx.r31.u32, ctx.r11.u32, ctx.r29.u32, ctx.r9.u32);
    ctx.r8.u64 = attached.flags;
    ctx.r7.u64 = std::countl_zero(uint32_t(interesting - ctx.r30.u32));
    ctx.r6.u64 = ctx.r7.u32 >> 5;
    ctx.r5.u64 = attached.flags & 1;
    ctx.r27.u64 |= ctx.r6.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r23.u32 - 7688);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
    ctx.r8.u64 = uint64_t(attached.old_count) + 1;
    ctx.r10.u64 = attached.old_count;
    ctx.r7.u64 = attached.next;
    ctx.r11.u64 = attached.next - 8;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 - 7684);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.r6.u64 = 1;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
      ctx.r5.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      VCall(80, 0x82BC1D74, ctx.r11, ctx.r10);
    }
  }

  void ReadNodeBindings() const {
    ctx.r3.u64 = Reader(ctx.r28);
    Read(108, 4, 0x82BC1BD4, ctx.r11, ctx.r10);
    ctx.r9.u64 = Word(108);
    ctx.r26.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r27.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r24.u64 = 0;
      do {
        ReadNodeBindingValue();
        AttachNodeBinding();
        ctx.r11.u64 = uint16_t(ctx.r24.u32 + 1);
        ctx.r10.u64 = Word(108);
        ctx.r24.u64 = ctx.r11.u64;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = ctx.r27.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r22.u64;
      VCall(64, 0x82BC1DB0, ctx.r11, ctx.r10);
    }
  }

  void ReadNodes() const {
    Enter(__savegprlr_14, 0x82BC1970, 272);
    ctx.r22.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r22.u64;
    VCall(120, 0x82BC1990, ctx.r11, ctx.r10);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r22.u64;
    VCall(60, 0x82BC19A8, ctx.r9, ctx.r8);
    ctx.r16.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r22.u64;
    VCall(20, 0x82BC19C0, ctx.r7, ctx.r6);
    ctx.r19.u64 = ctx.r28.u64 + 92;
    ctx.r20.u64 = ctx.r3.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r19.u64;
    Call(GrowRegion_823F9AE0, 0x82BC19D8);
    ctx.r3.u64 = Reader(ctx.r28);
    Read(116, 4, 0x82BC19F4, ctx.r11, ctx.r10);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 20);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
    ctx.r26.u64 = 0;
    ctx.r11.u64 += ctx.r10.u64;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    REX_STORE_U32(Local(104), 0);
    if (ctx.cr0.gt) {
      ctx.r14.u64 = ctx.r11.u64;
      ctx.r11.s64 = -2113929216;
      ctx.r17.s64 = ctx.r23.s64 = ctx.r21.s64 = ctx.r18.s64 = kBindingGlobals;
      ctx.r15.s64 = ctx.r11.s64 + 3224;
      do {
        ReadNodeRecord();
        ReadNodeBindings();
        Decrement(ctx.r14);
      } while (!ctx.cr0.eq);
    }
    ctx.r11.u64 = Word(116);
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5924, 0x82BC1DE0, ctx.r9);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_14, 272);
  }

  void ReadEventKey() const {
    ctx.r3.u64 = Reader(ctx.r31);
    Read(104, 4, 0x82BC2158, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(112, 4, 0x82BC217C, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(92, 4, 0x82BC21A0, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(108, 4, 0x82BC21C4, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(96, 4, 0x82BC21E8, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(100, 4, 0x82BC220C, ctx.r8, ctx.r7);

    ctx.r9.u64 = Word(96);
    ctx.r4.u64 = Word(92);
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = std::bit_cast<float>(Word(100));
    ctx.r8.u64 = Word(104);
    ctx.f11.f64 = std::bit_cast<float>(Word(108));
    ctx.f8.f64 = std::bit_cast<float>(Word(112));
    ctx.r29.u64 += ctx.r3.u64;
    REX_STORE_U64(Local(128), ctx.r9.u64);
    ctx.f12.u64 = ctx.r9.u64;
    REX_STORE_U64(Local(120), ctx.r4.u64);
    ctx.f13.u64 = ctx.r4.u64;
    REX_STORE_U64(Local(136), ctx.r8.u64);
    ctx.f10.u64 = ctx.r8.u64;
    ctx.f9.f64 = static_cast<double>(ctx.f10.s64);
    ctx.f7.f64 = static_cast<double>(ctx.f13.s64);
    ctx.f6.f64 = static_cast<double>(ctx.f12.s64);
    ctx.f5.f64 = static_cast<float>(ctx.f9.f64);
    ctx.f4.f64 = static_cast<float>(ctx.f7.f64);
    ctx.f3.f64 = static_cast<float>(ctx.f6.f64);
    const std::array fields{ctx.f5.f64, ctx.f8.f64, ctx.f4.f64, ctx.f11.f64,
                            ctx.f3.f64, ctx.f0.f64};
    const auto key = fable2_ui_append_stream_event_key(base, ctx.r30.u32, fields.data());
    ctx.r7.u64 = uint64_t(key.count) + uint32_t(key.count * 2);
    ctx.r6.u64 = uint64_t(key.count) + 1;
    ctx.r5.u64 = ctx.r28.u64 + 1;
    ctx.r10.u64 = uint16_t(ctx.r5.u32);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
    ctx.r28.u64 = ctx.r10.u64;
    ctx.r11.u64 = key.row;
    ctx.r3.u64 = key.old_flags;
    ctx.r9.u64 = uint32_t(ctx.r3.u32 * 4);
    ctx.xer.ca = false;
    ctx.r9.s64 = ctx.r9.s32 >> 2;
    ctx.r8.u64 = (ctx.r9.u64 + 1) & 0xffffffff3fffffffull;
    ctx.r8.u64 |= ctx.r3.u32 & 0xc0000000u;
    ctx.r6.u64 = REX_LOAD_U16(Local(82));
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r6.u32, ctx.xer);
  }

  void ReadEvent() const {
    ctx.r3.u64 = Reader(ctx.r31);
    Read(84, 4, 0x82BC2018, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(88, 4, 0x82BC203C, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(81, 1, 0x82BC2060, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(80, 1, 0x82BC2084, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r31);
    ctx.r29.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(82, 2, 0x82BC20A8, ctx.r11, ctx.r10);

    ctx.r11.u64 = REX_LOAD_U8(Local(80));
    ctx.r9.u64 = REX_LOAD_U8(Local(81));
    ctx.r29.u64 += ctx.r3.u64;
    const uint32_t flag_bits = (ctx.r9.u8 == 1 ? 2 : 0) | (ctx.r11.u8 == 1 ? 1 : 0);
    const uint32_t flags = std::rotr(flag_bits, 2);
    const uint32_t names = REX_LOAD_U32(ctx.r31.u32 + 124);
    ctx.r8.u64 = Word(88);
    const auto event = fable2_ui_append_stream_event(
        base, ctx.r30.u32, names, Word(84), ctx.r8.u32, flags);
    ctx.r6.u64 = flag_bits & 2;
    ctx.r9.u64 = uint32_t(event.count * 16);
    ctx.r3.u64 = flags;
    ctx.r7.u64 = event.name;
    ctx.r11.u64 = event.address;
    ctx.r5.u64 = uint64_t(event.count) + 1;
    ctx.r4.u64 = flag_bits;
    ctx.r10.u64 = event.start;
    ctx.r8.u64 = REX_LOAD_U16(Local(82));
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r28.u64 = 0;
    do {
      ReadEventKey();
    } while (ctx.cr6.lt);
  }

  void ReadEvents() const {
    Enter(__savegprlr_27, 0x82BC1FC0, 192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = Reader(ctx.r31);
    Read(116, 4, 0x82BC1FE8, ctx.r11, ctx.r10);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    ctx.r29.u64 = ctx.r27.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      do {
        ReadEvent();
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
        ++ctx.r27.u64;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = Word(116);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5860, 0x82BC230C, ctx.r9);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_27, 192);
  }

  void ReadDefinitionBinding() const {
    ctx.r3.u64 = Reader(ctx.r30);
    Read(112, 4, 0x82BC24E8, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r30);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(108, 4, 0x82BC250C, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r30);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(88, 4, 0x82BC2530, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r30);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(80, 4, 0x82BC2554, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r30);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Read(84, 4, 0x82BC2578, ctx.r11, ctx.r10);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 - 6804);
    ctx.r9.u64 = Word(88);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.r10.u64 = Word(80);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) {
      const auto tag = fable2_ui_decode_stream_binding_tag(ctx.r10.u32);
      ctx.r11.u64 = (std::rotr(ctx.r10.u32, 2) & 0x3fffffffu) | (ctx.r10.u32 & 0xc0000000u);
      ctx.r8.u64 = tag.extended_bits;
      ctx.r9.u64 = tag.kind_bits;
      ctx.r6.u64 = tag.index_bits;
      ctx.r5.u64 = tag.encoded;
      ctx.r4.u64 = tag.encoded & 0x1c;
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 20, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r26.u64;
        ctx.r4.u64 = Word(84);
        VCall(4, 0x82BC25D0, ctx.r11, ctx.r10);
        ctx.r10.u64 = Word(80);
        REX_STORE_U32(Local(84), ctx.r3.u32);
      }
    }

    ctx.r8.u64 = ctx.r10.u64;
    ++ctx.r29.u64;
    const uint32_t names = REX_LOAD_U32(ctx.r30.u32 + 124);
    const uint32_t link = REX_LOAD_U32(names + Word(108) * 4);
    ctx.r3.u64 = REX_LOAD_U32(names + Word(112) * 4);
    ctx.r6.u64 = Word(84);
    ctx.r4.u64 = Word(88);
    const auto record = fable2_ui_append_stream_definition_binding(
        base, ctx.r31.u32, ctx.r3.u32, ctx.r4.u32, ctx.r8.u32, ctx.r6.u32, link);
    ctx.r9.u64 = record.buffer;
    ctx.r5.u64 = link;
    ctx.r22.u64 = uint64_t(record.count) + 1;
    ctx.r7.u64 = record.flags;
    const auto count = fable2_ui_increment_stream_definition(base, ctx.r31.u32, 1);
    ctx.r11.u64 = Word(92);
    ctx.r6.u64 = count.entries;
    ctx.r10.u64 = count.previous;
    ctx.r4.u64 = uint64_t(count.previous) + 1;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
  }

  void ReadDefinitionEntry() const {
    ctx.r3.u64 = Reader(ctx.r30);
    Read(104, 4, 0x82BC244C, ctx.r11, ctx.r10);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r28.u64;
    ctx.r8.u64 = Word(104);
    const auto entry = fable2_ui_begin_stream_definition(base, ctx.r31.u32, 1, ctx.r8.u32);
    ctx.r7.u64 = uint64_t(entry.count) + 1;
    ctx.r9.u64 = uint32_t(entry.count * 8);
    ctx.r10.u64 = entry.buffer;
    ctx.r6.u64 = entry.next_index;
    const auto count = fable2_ui_increment_stream_definition(base, ctx.r31.u32, 0);
    ctx.r8.u64 = uint64_t(count.previous) + 1;
    ctx.r10.u64 = count.previous;
    ctx.r3.u64 = Reader(ctx.r30);
    Read(92, 4, 0x82BC24B8, ctx.r6, ctx.r11);
    ctx.r10.u64 = Word(92);
    ctx.r28.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r29.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ReadDefinitionBinding();
      if (!ctx.cr6.lt) break;
    }
  }

  void ReadDefinition() const {
    ctx.r3.u64 = Reader(ctx.r30);
    Read(100, 4, 0x82BC23C4, ctx.r11, ctx.r10);
    ctx.r9.u64 = Word(100);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 124);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r28.u64;
    ctx.r7.u64 = uint32_t(ctx.r9.u32 * 4);
    const uint32_t node = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
    const auto row = fable2_ui_begin_stream_definition(base, ctx.r31.u32, 0, node);
    ctx.r10.u64 = row.next_index;
    ctx.r9.u64 = uint32_t(row.count * 8);
    ctx.r6.u64 = uint64_t(row.count) + 1;
    ctx.r11.u64 = row.address;
    ctx.r3.u64 = Reader(ctx.r30);
    Read(96, 4, 0x82BC241C, ctx.r8, ctx.r7);
    ctx.r6.u64 = Word(96);
    ctx.r28.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r24.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    do {
      ReadDefinitionEntry();
      ctx.r11.u64 = Word(96);
      ++ctx.r24.u64;
      ctx.cr6.compare<uint32_t>(ctx.r24.u32, ctx.r11.u32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ReadDefinitions() const {
    Enter(__savegprlr_22, 0x82BC2330, 208);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r29.u64;
    VCall(136, 0x82BC2350, ctx.r11, ctx.r10);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r29.u64;
    VCall(60, 0x82BC2368, ctx.r9, ctx.r8);
    ctx.r7.u64 = Reader(ctx.r30);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r7.u64;
    Read(116, 4, 0x82BC238C, ctx.r6, ctx.r11);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
    ctx.r27.u64 = ctx.r28.u64 = ctx.r23.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r25.s64 = kBindingGlobals;
      do {
        ReadDefinition();
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
        ++ctx.r23.u64;
        ctx.cr6.compare<int32_t>(ctx.r23.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = Word(116);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5828, 0x82BC26B8, ctx.r9);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_22, 208);
  }

  void SetStageResult(PPCRegister& result) const {
    result.u64 = ctx.r3.u8;
    ctx.r31.u64 = fable2_ui_stream_stage_result(ctx.r28.u8, result.u8);
  }

  void LoadSection(PPCFunc* function, uint32_t resume) const {
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(function, resume);
    SetStageResult(ctx.r11);
  }

  bool CanLoadSection() const {
    ctx.r28.u64 = ctx.r31.u8;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void LoadStream() const {
    Enter(__savegprlr_28, 0x82BC10A8, 128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    VCall(20, 0x82BC10C8, ctx.r11, ctx.r10);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2113929216;
      ctx.r4.s64 = ctx.r11.s64 + 3224;
    }
    ctx.r3.u64 = Reader(ctx.r30);
    ctx.r11.s64 = -2113273856;
    ctx.r5.s64 = ctx.r11.s64 + 11936;
    VCall(12, 0x82BC10F8, ctx.r10, ctx.r9);
    ctx.r3.u64 = Reader(ctx.r30);
    VCall(20, 0x82BC110C, ctx.r8, ctx.r7);
    ctx.r31.u64 = ctx.r3.u64;
    if (!CanLoadSection()) {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(3, kStreamMessages - 6388, 0x82BC1138, ctx.r9);
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    }
    if (!ctx.cr6.eq) LoadSection(ProcessAndProcessAndProcess69_82BC12A0, 0x82BC114C);
    if (CanLoadSection()) LoadSection(ProcessAndProcessAndProcess70_82BC1560, 0x82BC116C);
    if (CanLoadSection()) {
      ctx.r3.u64 = ctx.r29.u64;
      VCall(60, 0x82BC1194, ctx.r11, ctx.r10);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess77_82BC2DA0, 0x82BC11A0);
      SetStageResult(ctx.r9);
    }
    if (CanLoadSection()) LoadSection(ProcessAndProcessAndProcess71_82BC1968, 0x82BC11C0);
    if (CanLoadSection()) LoadSection(ProcessAndProcessAndProcess72_82BC1DF8, 0x82BC11E0);
    if (CanLoadSection()) {
      ctx.r3.u64 = ctx.r29.u64;
      VCall(132, 0x82BC1208, ctx.r11, ctx.r10);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess73_82BC1FB8, 0x82BC1214);
      SetStageResult(ctx.r9);
    }
    if (CanLoadSection()) LoadSection(ProcessAndProcessAndProcess74_82BC2328, 0x82BC1234);
    if (CanLoadSection()) LoadSection(ProcessAndProcessAndProcess75_82BC26D0, 0x82BC1254);
    if (CanLoadSection()) LoadSection(ProcessAndProcessAndProcess76_82BC2860, 0x82BC1274);
    ctx.r3.u64 = Reader(ctx.r30);
    VCall(16, 0x82BC1290, ctx.r11, ctx.r10);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 128);
  }

  bool HeaderByteOrder() const {
    ctx.r3.u64 = Reader(ctx.r31);
    Read(80, 1, 0x82BC12D0, ctx.r11, ctx.r10);
    ctx.r7.u64 = REX_LOAD_U8(Local(80));
    ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 141);
    ctx.r27.s64 = kReportFunction;
    ctx.r6.u64 = std::countl_zero(ctx.r7.u32);
    ctx.r5.u64 = ctx.r6.u32 >> 5;
    ctx.r30.u64 = ctx.r5.u32 ^ 1;
    ctx.r4.u64 = ctx.r30.u8;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r8.u32, ctx.xer);
    if (ctx.cr6.eq) return true;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 140);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 6360, 0x82BC131C, ctx.r9);
      return false;
    }
    ctx.r11.s64 = kStreamMessages;
    Report(1, kStreamMessages - 6216, 0x82BC1340, ctx.r10);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.s64 = -2113929216 + 3224;
    Report(1, ctx.r11.s64, 0x82BC1368, ctx.r10);
    return true;
  }

  bool ReadHeaderVersion() const {
    ctx.r11.u64 = Reader(ctx.r31);
    fable2_ui_set_stream_byte_order(base, ctx.r11.u32, ctx.r30.u32);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(82, 1, 0x82BC138C, ctx.r10, ctx.r9);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(96, 4, 0x82BC13A8, ctx.r8, ctx.r7);
    ctx.r29.u64 = ctx.r30.u64 = 0;
    do {
      ctx.r3.u64 = Reader(ctx.r31);
      ctx.r11.u64 = ctx.r1.u64 + 112;
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r30.u64 + ctx.r11.u64;
      VCall(4, 0x82BC13D0, ctx.r11, ctx.r10);
      ++ctx.r30.u64;
      ctx.r29.u64 += ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 8, ctx.xer);
    } while (ctx.cr6.lt);
    ctx.r3.u64 = Reader(ctx.r31);
    ctx.r11.u64 = 0;
    REX_STORE_U8(Local(120), 0);
    Read(88, 4, 0x82BC1404, ctx.r10, ctx.r9);
    ctx.r8.u64 = Word(88);
    ctx.r30.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 3, ctx.xer);
    if (ctx.cr6.eq) return true;
    ctx.r11.s64 = kStreamMessages;
    Report(2, kStreamMessages - 6128, 0x82BC142C, ctx.r10);
    return false;
  }

  bool ReadHeaderFields() const {
    ctx.r3.u64 = Reader(ctx.r31);
    Read(100, 4, 0x82BC1454, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(84, 2, 0x82BC1478, ctx.r8, ctx.r7);
    ctx.r6.u64 = Reader(ctx.r31);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.r29.u64 = REX_LOAD_U16(Local(84));
    ctx.r3.u64 = ctx.r6.u64;
    Read(84, 2, 0x82BC14A0, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r31);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.r26.u64 = REX_LOAD_U16(Local(84));
    ctx.r3.u64 = ctx.r9.u64;
    Read(81, 1, 0x82BC14C8, ctx.r7, ctx.r6);
    ctx.r4.u64 = REX_LOAD_U8(Local(81));
    ctx.r30.u64 += ctx.r3.u64;
    fable2_ui_set_stream_dimensions(base, ctx.r28.u32, ctx.r29.u16, ctx.r26.u16, ctx.r4.u8);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(92, 4, 0x82BC14F8, ctx.r11, ctx.r10);
    ctx.r9.u64 = Word(92);
    ctx.r30.u64 += ctx.r3.u64;
    fable2_ui_set_stream_revision(base, ctx.r28.u32, ctx.r9.u32);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(104, 1, 0x82BC1520, ctx.r8, ctx.r7);
    ctx.r6.u64 = Word(96);
    ctx.r5.u64 = ctx.r3.u64 + ctx.r30.u64;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r6.u32, ctx.xer);
    if (ctx.cr6.eq) return true;
    ctx.r11.s64 = kStreamMessages;
    Report(2, kStreamMessages - 6016, 0x82BC1548, ctx.r10);
    return false;
  }

  void ReadHeader() const {
    Enter(__savegprlr_26, 0x82BC12A8, 192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r3.u64 = HeaderByteOrder() && ReadHeaderVersion() && ReadHeaderFields();
    Leave(__restgprlr_26, 192);
  }

  void ReadGroupRecord() const {
    ctx.r3.u64 = Reader(ctx.r28);
    Read(88, 4, 0x82BC1E94, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r28);
    ctx.r30.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(80, 4, 0x82BC1EB8, ctx.r8, ctx.r7);
    ctx.r6.u64 = Word(88);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + 124);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r30.u64;
    ctx.r4.u64 = uint32_t(ctx.r6.u32 * 4);
    const uint32_t count = Word(80);
    const auto group = fable2_ui_append_stream_index_group(
        base, ctx.r31.u32, ctx.r5.u32, ctx.r6.u32, count);
    ctx.r3.u64 = group.at;
    ctx.r30.u64 = 0;
    ctx.r10.u64 = count;
    ctx.r9.u64 = uint64_t(group.count) + 1;
    ctx.r8.u64 = group.name;
    ctx.r7.u64 = group.at;
    ctx.r11.u64 = group.next - 8;
    ctx.r6.u64 = group.next;
    ctx.r5.u64 = Word(80);
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    do {
      ctx.r3.u64 = Reader(ctx.r28);
      Read(92, 4, 0x82BC1F24, ctx.r11, ctx.r10);
      ctx.r29.u64 += ctx.r3.u64;
      ctx.r4.u64 = Word(92);
      ctx.r3.u64 = ctx.r27.u64;
      VCall(4, 0x82BC1F40, ctx.r9, ctx.r8);
      const auto reference = fable2_ui_append_stream_reference(
          base, ctx.r31.u32, ctx.r3.u32);
      ctx.r7.u64 = reference.at;
      ++ctx.r30.u64;
      ctx.r6.u64 = uint64_t(reference.count) + 1;
      ctx.r11.u64 = reference.next - 4;
      ctx.r5.u64 = reference.next;
      ctx.r4.u64 = Word(80);
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r4.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ReadIndexGroups() const {
    Enter(__savegprlr_26, 0x82BC1E00, 160);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    VCall(124, 0x82BC1E20, ctx.r11, ctx.r10);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    VCall(60, 0x82BC1E38, ctx.r9, ctx.r8);
    ctx.r7.u64 = Reader(ctx.r28);
    ctx.r6.u64 = 0;
    ctx.r27.u64 = ctx.r3.u64;
    REX_STORE_U32(Local(84), 0);
    ctx.r29.u64 = 0;
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r1.u64 + 84;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.r3.u64 = ctx.r7.u64;
    Invoke(0x82BC1E68, ctx.r11.u64);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 28);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r26.u64 = ctx.r11.u64;
      do {
        ReadGroupRecord();
        ctx.xer.ca = ctx.r26.u32 != 0;
        --ctx.r26.u64;
        ctx.cr0.compare<int32_t>(ctx.r26.s32, 0, ctx.xer);
      } while (!ctx.cr0.eq);
    }
    ctx.r11.u64 = Word(84);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5892, 0x82BC1FA0, ctx.r9);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_26, 160);
  }

  void ReadBindingRecord() const {
    ctx.r3.u64 = Reader(ctx.r29);
    Read(84, 4, 0x82BC2794, ctx.r11, ctx.r10);
    ctx.r9.u64 = Reader(ctx.r29);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(80, 4, 0x82BC27B8, ctx.r8, ctx.r7);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 7960);
    ctx.r6.u64 = Word(84);
    ctx.r28.u64 += ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r26.u64;
      ctx.r4.u64 = Word(80);
      VCall(4, 0x82BC27E4, ctx.r11, ctx.r10);
      REX_STORE_U32(Local(80), ctx.r3.u32);
    }
    ctx.xer.ca = ctx.r30.u32 != 0;
    --ctx.r30.u64;
    ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    ctx.r10.u64 = Word(84);
    ctx.r7.u64 = Word(80);
    const auto binding = fable2_ui_append_stream_binding(
        base, ctx.r31.u32, ctx.r10.u32, ctx.r7.u32);
    ctx.r9.u64 = ctx.r6.u64 = binding.at;
    ctx.r8.u64 = uint64_t(binding.count) + 1;
    ctx.r11.u64 = binding.next - 8;
    ctx.r5.u64 = binding.next;
  }

  void ReadBindings() const {
    Enter(__savegprlr_26, 0x82BC26D8, 160);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    VCall(60, 0x82BC26F8, ctx.r11, ctx.r10);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    VCall(140, 0x82BC2710, ctx.r9, ctx.r8);
    ctx.r7.u64 = Reader(ctx.r29);
    ctx.r28.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(Local(88), 0);
    ctx.r3.u64 = ctx.r7.u64;
    Read(88, 4, 0x82BC273C, ctx.r6, ctx.r11);
    ctx.r10.s64 = ctx.r27.s64 = kBindingGlobals;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 7964);
    ctx.r9.u64 = ctx.r11.u32 & 1;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 68);
    if (ctx.cr6.eq) {
      ctx.r9.s64 = -2113929216;
      ctx.r11.u64 |= 1;
      ctx.r3.s64 = ctx.r9.s64 + 3336;
      REX_STORE_U32(ctx.r10.u32 + 7964, ctx.r11.u32);
      Call(HashCstring_82188CF0, 0x82BC276C);
      REX_STORE_U32(ctx.r27.u32 + 7960, ctx.r3.u32);
    }
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      do {
        ReadBindingRecord();
      } while (!ctx.cr0.eq);
    }
    ctx.r11.u64 = Word(88);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kReportFunction;
      ctx.r10.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5800, 0x82BC2848, ctx.r9);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_26, 160);
  }
  void LoadNestedStream() const {
    Enter(__savegprlr_27, 0x82BC4980, 128);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    ctx.r31.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.s64 = -2113929216 + 3224;
    ctx.r3.u64 = Reader(ctx.r30);
    ctx.r10.s64 = -2113273856;
    ctx.r4.u64 = ctx.r11.u64;
    ctx.r5.s64 = ctx.r10.s64 + 11936;
    VCall(12, 0x82BC49C8, ctx.r9, ctx.r8);
    ctx.r3.u64 = Reader(ctx.r30);
    VCall(20, 0x82BC49DC, ctx.r7, ctx.r6);
    ctx.r5.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess88_82BC4A78, 0x82BC49F0);
      ctx.r31.u64 = ctx.r3.u32 & 1;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndProcessAndProcess89_82BC4C90, 0x82BC4A08);
        ctx.r11.u64 = ctx.r3.u8;
        ctx.r31.u64 = fable2_ui_stream_stage_result(ctx.r11.u8, ctx.r31.u8);
      }
      ctx.r29.u64 = ctx.r31.u8;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r27.u64;
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndProcessAndProcess90_82BC4D98, 0x82BC4A2C);
        ctx.r11.u64 = ctx.r3.u8;
        ctx.r31.u64 = fable2_ui_stream_stage_result(ctx.r11.u8, ctx.r29.u8);
      }
      ctx.r29.u64 = ctx.r31.u8;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndProcessAndProcess91_82BC5330, 0x82BC4A4C);
        ctx.r11.u64 = ctx.r3.u8;
        ctx.r31.u64 = fable2_ui_stream_stage_result(ctx.r11.u8, ctx.r29.u8);
      }
      ctx.r3.u64 = Reader(ctx.r30);
      VCall(16, 0x82BC4A68, ctx.r11, ctx.r10);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_27, 128);
  }

  void ReadNestedHeaderBytes(uint32_t offset, uint32_t resume) const {
    do {
      ctx.r3.u64 = Reader(ctx.r31);
      ctx.r11.u64 = ctx.r1.u64 + offset;
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r30.u64 + ctx.r11.u64;
      VCall(4, resume, ctx.r11, ctx.r10);
      ++ctx.r30.u64;
      ctx.r29.u64 = ctx.r3.u64 + ctx.r29.u64;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 8, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ReadNestedHeader() const {
    Enter(__savegprlr_28, 0x82BC4A80, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = Reader(ctx.r31);
    Read(80, 1, 0x82BC4AA4, ctx.r11, ctx.r10);
    ctx.r7.u64 = REX_LOAD_U8(Local(80));
    ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 65);
    ctx.r28.s64 = kReportFunction;
    ctx.r6.u64 = std::countl_zero(ctx.r7.u32);
    ctx.r5.u64 = ctx.r6.u32 >> 5;
    ctx.r30.u64 = ctx.r5.u64 ^ 1;
    ctx.r4.u64 = ctx.r30.u8;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r8.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 64);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kReportFunction;
        ctx.r10.s64 = kStreamMessages;
        Report(2, kStreamMessages - 6360, 0x82BC4AF0, ctx.r9);
        ctx.r3.u64 = 0;
        Leave(__restgprlr_28, 160);
        return;
      }
      ctx.r11.s64 = kStreamMessages;
      Report(1, kStreamMessages - 6216, 0x82BC4B14, ctx.r10);
    }
    ctx.r11.u64 = Reader(ctx.r31);
    fable2_ui_set_stream_byte_order(base, ctx.r11.u32, ctx.r30.u32);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(81, 1, 0x82BC4B38, ctx.r10, ctx.r9);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(96, 2, 0x82BC4B54, ctx.r8, ctx.r7);
    ctx.r3.u64 = Reader(ctx.r31);
    Read(88, 4, 0x82BC4B70, ctx.r6, ctx.r11);
    ctx.r29.u64 = ctx.r30.u64 = 0;
    ReadNestedHeaderBytes(104, 0x82BC4B98);
    ctx.r3.u64 = Reader(ctx.r31);
    ctx.r11.u64 = 0;
    REX_STORE_U8(Local(112), ctx.r11.u8);
    Read(84, 4, 0x82BC4BCC, ctx.r10, ctx.r9);
    ctx.r8.u64 = Word(84);
    ctx.r30.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 2, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kStreamMessages;
      Report(2, kStreamMessages - 5032, 0x82BC4BF4, ctx.r10);
      ctx.r3.u64 = 0;
      Leave(__restgprlr_28, 160);
      return;
    }
    ctx.r3.u64 = Reader(ctx.r31);
    Read(92, 4, 0x82BC4C1C, ctx.r11, ctx.r10);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r30.u64;
    ctx.r30.u64 = 0;
    ReadNestedHeaderBytes(96, 0x82BC4C44);
    ctx.r11.u64 = Word(88);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ctx.r3.u64 = 1;
    else {
      ctx.r11.s64 = kStreamMessages;
      Report(2, kStreamMessages - 4924, 0x82BC4C78, ctx.r10);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_28, 160);
  }

  void ReserveNestedStream() const {
    Enter(__savegprlr_27, 0x82BC4C98, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = Reader(ctx.r31);
    Read(80, 4, 0x82BC4CC0, ctx.r11, ctx.r10);
    ctx.r3.u64 = Reader(ctx.r31);
    ctx.r4.u64 = ctx.r31.u64 + 68;
    ctx.r5.u64 = 4;
    VCall(4, 0x82BC4CDC, ctx.r9, ctx.r8);
    ctx.r7.u64 = Reader(ctx.r31);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r31.u64 + 72;
    ctx.r5.u64 = 4;
    ctx.r3.u64 = ctx.r7.u64;
    VCall(4, 0x82BC4D00, ctx.r6, ctx.r11);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
    const auto layout = fable2_ui_set_nested_stream_capacity(
        base, ctx.r30.u32, REX_LOAD_U32(ctx.r31.u32 + 68), ctx.r8.u32);
    ctx.r7.s64 = ctx.r6.s64 = kStreamMessages;
    ctx.r9.u64 = layout.node_bytes;
    ctx.r10.u64 = layout.doubled_links;
    ctx.r28.s64 = kStreamMessages - 5464;
    ctx.r5.u64 = layout.link_units;
    ctx.r27.s64 = kStreamMessages - 5352;
    ctx.r11.u64 = layout.link_bytes;
    ctx.r29.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r31.u64 = layout.total;
    AllocateTable(ctx.r31.u64, ctx.r27.u64, ctx.r28.u64, 82, 0x82BC4D40);
    ctx.r4.u64 = Word(80);
    SetField(ctx.r30, 20, ctx.r3);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r4.s32, ctx.xer);
    FinishNestedRead(-4892, 0x82BC4D80);
    Leave(__restgprlr_27, 144);
  }

  void FinishNestedRead(int64_t message_offset, uint32_t resume) const {
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
      return;
    }
    ctx.r11.s64 = kReportFunction;
    ctx.r10.s64 = kStreamMessages;
    Report(2, kStreamMessages + message_offset, resume, ctx.r9);
    ctx.r3.u64 = 0;
  }

  void ReadNestedNodeField(uint64_t address, uint32_t length, uint32_t resume,
                           PPCRegister& reader, PPCRegister& table, PPCRegister& method) const {
    reader.u64 = Reader(ctx.r30);
    ctx.r3.u64 = reader.u64;
    ctx.r5.u64 = length;
    ctx.r4.u64 = address;
    VCall(4, resume, table, method);
  }

  void ReadNestedNodeField(uint64_t address, uint32_t length, uint32_t resume,
                           bool use_r9) const {
    if (use_r9) ReadNestedNodeField(address, length, resume, ctx.r9, ctx.r8, ctx.r7);
    else ReadNestedNodeField(address, length, resume, ctx.r6, ctx.r11, ctx.r10);
  }

  void AllocateNestedNode() const {
    ctx.r3.u64 = Reader(ctx.r30);
    Read(88, 4, 0x82BC4E18, ctx.r11, ctx.r10);
    ctx.r11.u64 = Word(88);
    ctx.r28.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (ctx.cr6.eq) ctx.r29.u64 = ctx.r25.u64;
    else {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
      ctx.r9.u64 = uint32_t(ctx.r11.u32 * 4);
      ctx.r29.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
    }

    const auto node = fable2_ui_reserve_nested_stream_node(base, ctx.r26.u32);
    ctx.r5.u64 = 256;
    ctx.r10.u64 = node.buffer;
    ctx.r4.u64 = 0;
    ctx.r9.u64 = node.offset;
    ctx.r11.u64 = node.count;
    ctx.r31.u64 = node.node;
    ctx.r3.u64 = ctx.r31.u64;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BC4E64);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 251);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    ctx.r9.u64 = fable2_ui_set_nested_stream_node_flag(base, ctx.r31.u32, 0xff, 32);
    if (!ctx.cr6.eq) {
      fable2_ui_link_nested_stream_node(base, ctx.r31.u32, ctx.r29.u32);
      // The original loop stops on a null child or sibling before storing the new link.
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 251);
    ctx.r4.u64 = ctx.r1.u64 + 92;
    REX_STORE_U32(Local(92), ctx.r31.u32);
    ctx.r3.u64 = ctx.r24.u64;
    fable2_ui_set_nested_stream_byte(base, ctx.r31.u32, 9, ctx.r23.u8);
    ctx.r10.u64 = fable2_ui_set_nested_stream_node_flag(base, ctx.r31.u32, 0xf3, 0);
    Call(ProcessFloatToInt_82BAE368, 0x82BC4ED4);
  }

  void ReadNestedNodeFields() const {
    ctx.r3.u64 = Reader(ctx.r30);
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r31.u64;
    VCall(4, 0x82BC4EF0, ctx.r9, ctx.r8);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r28.u64;
    ReadNestedNodeField(ctx.r31.u64 + 10, 1, 0x82BC4F14, ctx.r7, ctx.r6, ctx.r11);
    ctx.r28.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r29.u64 = ctx.r25.u64;
    do {
      ctx.r3.u64 = Reader(ctx.r30);
      ctx.r11.u64 = ctx.r1.u64 + 82;
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r29.u64 + ctx.r11.u64;
      VCall(4, 0x82BC4F3C, ctx.r11, ctx.r10);
      ++ctx.r29.u64;
      ctx.r28.u64 = ctx.r3.u64 + ctx.r28.u64;
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 3, ctx.xer);
    } while (ctx.cr6.lt);

    ctx.r3.u64 = Reader(ctx.r30);
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r31.u64 + 12;
    VCall(4, 0x82BC4F68, ctx.r11, ctx.r10);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r28.u64;
    constexpr std::array<uint32_t, 10> field_resumes{
        0x82BC4F8C, 0x82BC4FB0, 0x82BC4FD4, 0x82BC4FF8, 0x82BC501C,
        0x82BC5040, 0x82BC5064, 0x82BC5088, 0x82BC50AC, 0x82BC50D0};
    for (uint32_t index = 0; index < field_resumes.size(); ++index) {
      ReadNestedNodeField(ctx.r31.u64 + 16 + 4 * index, 4, field_resumes[index], index % 2 == 0);
      ctx.r29.u64 = ctx.r3.u64 + ctx.r29.u64;
    }
    ctx.r28.u64 = ctx.r29.u64;
    ReadNestedNodeField(ctx.r31.u64 + 56, 4, 0x82BC50F4, true);

    constexpr std::array<uint32_t, 6> coordinate_resumes{
        0x82BC511C, 0x82BC5140, 0x82BC5164, 0x82BC518C, 0x82BC51B0, 0x82BC51D4};
    for (uint32_t index = 0; index < coordinate_resumes.size(); ++index) {
      if (index % 3 == 0) ctx.r29.u64 = ctx.r31.u64 + 188 + 4 * index;
      ctx.r28.u64 = ctx.r3.u64 + ctx.r28.u64;
      ReadNestedNodeField(ctx.r29.u64 + 4 * (index % 3), 4,
                          coordinate_resumes[index], index % 2 != 0);
    }
    ctx.r29.u64 = ctx.r3.u64 + ctx.r28.u64;
    ReadNestedNodeField(ctx.r31.u64 + 224, 4, 0x82BC51F8, false);
    constexpr std::array<uint32_t, 4> tail_resumes{0x82BC521C, 0x82BC5240, 0x82BC5264, 0x82BC5288};
    constexpr std::array<uint32_t, 4> tail_offsets{250, 249, 248, 252};
    for (uint32_t index = 0; index < tail_resumes.size(); ++index) {
      ctx.r29.u64 = ctx.r3.u64 + ctx.r29.u64;
      ReadNestedNodeField(ctx.r31.u64 + tail_offsets[index], index == 3 ? 4 : 1,
                          tail_resumes[index], index % 2 == 0);
    }
    ctx.r9.u64 = Reader(ctx.r30);
    REX_STORE_U8(Local(80), ctx.r25.u8);
    ctx.r29.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r3.u64 = ctx.r9.u64;
    Read(80, 1, 0x82BC52B0, ctx.r8, ctx.r7);
    ctx.r4.u64 = REX_LOAD_U8(Local(80));
    ctx.r29.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r3.u64 = std::countl_zero(ctx.r4.u32);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    ctx.r11.u64 = ctx.r3.u32 >> 5;
    ctx.r10.u64 = ctx.r11.u64 ^ 1;
    ctx.r5.u64 = fable2_ui_set_nested_stream_node_flag(
        base, ctx.r31.u32, 0xfd, ctx.r10.u8 << 1);
    if (ctx.cr6.eq) SetField(ctx.r22, 0, ctx.r31);
  }

  void ReadNestedNodes() const {
    Enter(__savegprlr_22, 0x82BC4DA0, 192);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r22.u64 = ctx.r5.u64;
    ctx.r3.u64 = Reader(ctx.r30);
    Read(96, 4, 0x82BC4DCC, ctx.r11, ctx.r10);
    ctx.r24.u64 = ctx.r30.u64 + 16;
    ctx.r25.u64 = 0;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 68);
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r24.u64;
    ctx.r29.u64 = ctx.r25.u64;
    Call(ProcessAndClearIndexedRegion_82BBF648, 0x82BC4DE8);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 68);
    ctx.r27.u64 = ctx.r25.u64;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r23.u64 = 1;
      do {
        AllocateNestedNode();
        ReadNestedNodeFields();
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 68);
        ++ctx.r27.u64;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = Word(96);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
    FinishNestedRead(-4860, 0x82BC5314);
    Leave(__restgprlr_22, 192);
  }

  void ReadNestedLinks() const {
    Enter(__savegprlr_26, 0x82BC5338, 144);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = Reader(ctx.r28);
    Read(80, 4, 0x82BC5360, ctx.r11, ctx.r10);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 72);
    ctx.r29.u64 = ctx.r26.u64 = ctx.r27.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) do {
      const auto link = fable2_ui_append_nested_stream_link(base, ctx.r30.u32);
      ctx.r5.u64 = 4;
      ctx.r10.u64 = link.doubled;
      ctx.r9.u64 = link.node_bytes;
      ctx.r8.u64 = link.buffer;
      ctx.r7.u64 = link.count;
      ctx.r6.u64 = link.link_units;
      ctx.r11.u64 = link.offset;
      ctx.r31.u64 = link.link;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = Reader(ctx.r28);
      VCall(4, 0x82BC53D0, ctx.r11, ctx.r10);
      ctx.r9.u64 = Reader(ctx.r28);
      ctx.r26.u64 = ctx.r3.u64 + ctx.r26.u64;
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r31.u64 + 10;
      ctx.r3.u64 = ctx.r9.u64;
      VCall(4, 0x82BC53F4, ctx.r8, ctx.r7);
      ctx.r6.u64 = REX_LOAD_U32(ctx.r28.u32 + 72);
      ++ctx.r27.u64;
      ctx.r26.u64 = ctx.r3.u64 + ctx.r26.u64;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r6.s32, ctx.xer);
    } while (ctx.cr6.lt);
    ctx.r11.u64 = Word(80);
    ctx.cr6.compare<int32_t>(ctx.r26.s32, ctx.r11.s32, ctx.xer);
    FinishNestedRead(-4824, 0x82BC5430);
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
    StreamSections{{ctx, base}}.operation(); \
  }
#include "RustUiStreamSections.inc"
#undef UI_ENTRY
#undef UI_CALLEE

#endif
