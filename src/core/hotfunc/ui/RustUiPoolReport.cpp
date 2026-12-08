#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiPoolReport.inc"
#undef UI_ENTRY
DECLARE_REX_FUNC(sub_82BAA9C0);
DECLARE_REX_FUNC(sub_82CA5868);
DECLARE_REX_FUNC(__savegprlr_17);
DECLARE_REX_FUNC(__restgprlr_17);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(sub_82BAA830);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(Serialize_82CA3EB8);

namespace {

constexpr int64_t kPoolPage = -2092367872;
constexpr int64_t kTextPage = -2112880640;

struct DiagnosticSink { uint32_t vtable, method, bytes; };
struct DiagnosticCounters { uint32_t counts[4]; int64_t kib[4]; bool carried; };
struct DiagnosticFootprint { uint32_t before; uint64_t bytes; uint32_t kib; };
struct ExternalReport { int64_t base; uint32_t count; };
struct ExternalReportRow { uint32_t fields[4]; };
struct DetailedPoolSummary {
  int64_t label_a, label_b;
  uint32_t category;
  int64_t bytes;
  uint32_t items;
  uint64_t available;
  int64_t available_kib;
  bool carried;
};
struct DetailedPoolTotals { uint32_t values[5]; int64_t kib; bool carried; };
struct DetailedPoolRow { uint32_t words[5]; int64_t kib; bool carried; };
struct DiagnosticPeakLine { uint32_t values[10]; };
struct DiagnosticMode { bool counts, totals; };

extern "C" {
uint64_t fable2_ui_change_pool_accounting(uint8_t*, int32_t);
uint32_t fable2_ui_default_diagnostic_pool(uint8_t*);
DiagnosticSink fable2_ui_diagnostic_sink(uint8_t*, uint32_t, uint32_t, bool);
DiagnosticCounters fable2_ui_diagnostic_counters(uint8_t*, uint32_t, bool);
DiagnosticFootprint fable2_ui_diagnostic_footprint(uint8_t*);
int64_t fable2_ui_default_diagnostic_counters();
ExternalReport fable2_ui_external_pool_report(uint8_t*);
ExternalReportRow fable2_ui_extract_external_pool_row(uint8_t*, uint32_t);
DetailedPoolSummary fable2_ui_detailed_pool_summary(uint8_t*, uint32_t, uint8_t, uint8_t);
DetailedPoolTotals fable2_ui_detailed_pool_totals(uint8_t*, uint32_t);
uint32_t fable2_ui_detailed_pool_row_bytes(uint8_t*, uint32_t);
DetailedPoolRow fable2_ui_detailed_pool_row(uint8_t*, uint32_t, uint32_t);
DiagnosticPeakLine fable2_ui_diagnostic_peak_line(uint8_t*, uint32_t, uint32_t, bool);
DiagnosticMode fable2_ui_diagnostic_mode(uint32_t);
}

struct PoolReport : fable2::ui::GuestFrame {
  void Dispatch(uint64_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void EmitTitle(uint64_t receiver, int32_t offset, uint32_t length, uint32_t emit,
                 uint32_t fallback) const {
    const uint32_t local = static_cast<uint32_t>(receiver);
    const auto sink = fable2_ui_diagnostic_sink(base, local, 0, false);
    ctx.r4.s64 = kTextPage + offset;
    if (local == 0) {
      ctx.r11.s64 = kTextPage;
      ctx.r10.u64 = sink.method;
      ctx.r3.u64 = 0;
      Dispatch(ctx.r10.u64, fallback);
    } else {
      ctx.r11.u64 = sink.vtable;
      ctx.r10.s64 = kTextPage;
      ctx.r9.u64 = sink.method;
      ctx.r5.u64 = length;
      ctx.r3.u64 = receiver;
      Dispatch(ctx.r9.u64, emit);
    }
  }

  void EmitBuffer(uint64_t receiver, uint32_t offset, uint32_t emit, uint32_t fallback) const {
    const uint32_t local = static_cast<uint32_t>(receiver);
    ctx.cr6.compare<uint32_t>(local, 0, ctx.xer);
    ctx.r4.u64 = ctx.r1.u64 + offset;
    const auto sink = fable2_ui_diagnostic_sink(base, local, ctx.r4.u32, true);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = sink.method;
      ctx.r3.u64 = 0;
      Dispatch(ctx.r11.u64, fallback);
    } else {
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r10.u64 = ctx.r4.u64;
      ctx.r11.u64 = uint64_t(sink.bytes) + 1;
      ctx.r8.u64 = sink.bytes;
      ctx.r9.u64 = sink.vtable;
      ctx.r7.u64 = sink.method;
      ctx.r5.u64 = sink.bytes;
      ctx.r3.u64 = receiver;
      Dispatch(ctx.r7.u64, emit);
    }
  }

  void FormatLine(bool active, bool aggregate, uint32_t resume) const {
    const auto counters = fable2_ui_diagnostic_counters(base, ctx.r1.u32, active);
    ctx.r3.u64 = ctx.r1.u64 + 176;
    ctx.r4.u64 = 256;
    ctx.r6.s64 = counters.kib[3];
    ctx.r7.u64 = counters.counts[3];
    ctx.r8.s64 = counters.kib[2];
    ctx.r9.u64 = counters.counts[2];
    ctx.r10.s64 = counters.kib[0];
    ctx.xer.ca = counters.carried;
    if (aggregate) {
      ctx.r5.u64 = active ? ctx.r30.u64 : ctx.r29.u64;
      if (active) {
        ctx.r11.s64 = counters.kib[1];
        ctx.r30.u64 = counters.counts[0];
        ctx.r29.u64 = counters.counts[1];
      } else {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 172);
        ctx.r29.u64 = counters.counts[0];
      }
    } else if (active) {
      ctx.r30.s64 = kTextPage - 14492;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r26.u64 = counters.counts[1];
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 156);
    } else {
      ctx.r29.s64 = kTextPage - 14548;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r26.u64 = counters.counts[0];
      ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 172);
      ctx.r11.u64 = counters.counts[1];
    }
    Call(Serialize_82CA3EB8, resume);
  }

  void PrintPoolReport() const {
    Enter(__savegprlr_26, 0x82BAADE8, 496);
    ctx.r28.s64 = kPoolPage;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r27.s64 = -2093940736;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r11.u64 = fable2_ui_change_pool_accounting(base, 64);
    EmitTitle(ctx.r31.u64, -14664, 40, 0x82BAAE28, 0x82BAAE44);

    ctx.r11.s64 = kPoolPage;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    ctx.r5.u64 = 64;
    ctx.r30.u64 = fable2_ui_default_diagnostic_pool(base);
    ctx.r4.u64 = ctx.r30.u64 + 1472;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BAAE5C);
    ctx.r4.u64 = ctx.r30.u64 + 1536;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    Call(sub_82BAA830, 0x82BAAE68);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    EmitTitle(ctx.r31.u64, -14616, 67, 0x82BAAE90, 0x82BAAEAC);
    FormatLine(false, false, 0x82BAAF10);
    EmitBuffer(ctx.r31.u64, 176, 0x82BAAF54, 0x82BAAF6C);
    FormatLine(true, false, 0x82BAAFD0);
    EmitBuffer(ctx.r31.u64, 176, 0x82BAB014, 0x82BAB02C);

    const int64_t totals = fable2_ui_default_diagnostic_counters();
    ctx.r11.s64 = totals + 7176;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    ctx.r4.s64 = totals;
    ctx.r5.u64 = 64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BAB040);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    EmitTitle(ctx.r31.u64, -14436, 6, 0x82BAB068, 0x82BAB084);
    FormatLine(false, true, 0x82BAB0E0);
    EmitBuffer(ctx.r31.u64, 176, 0x82BAB124, 0x82BAB13C);
    FormatLine(true, true, 0x82BAB198);
    EmitBuffer(ctx.r31.u64, 176, 0x82BAB1DC, 0x82BAB1F4);

    const auto footprint = fable2_ui_diagnostic_footprint(base);
    ctx.r11.u64 = footprint.before;
    ctx.r10.s64 = kTextPage;
    ctx.r4.u64 = 256;
    ctx.r9.u64 = footprint.bytes;
    ctx.r5.s64 = kTextPage - 14428;
    ctx.r6.u64 = footprint.kib;
    ctx.r3.u64 = ctx.r1.u64 + 176;
    Call(Serialize_82CA3EB8, 0x82BAB214);
    EmitBuffer(ctx.r31.u64, 176, 0x82BAB258, 0x82BAB280);
    ctx.r11.u64 = fable2_ui_change_pool_accounting(base, -64);
    Leave(__restgprlr_26, 496);
  }

  void PrintExternalPoolReport() const {
    Enter(__savegprlr_26, 0x82BAB2A0, 400);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r26.s64 = -2093940736;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    EmitTitle(ctx.r29.u64, -14400, 38, 0x82BAB2D0, 0x82BAB2EC);

    const auto table = fable2_ui_external_pool_report(base);
    ctx.r11.s64 = table.base + 20320;
    ctx.r10.s64 = -2101673984;
    ctx.r31.s64 = table.base;
    ctx.r6.s64 = ctx.r10.s64 - 21040;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 20;
    ctx.r28.u64 = table.count;
    ctx.r4.u64 = ctx.r28.u64;
    Call(sub_82CA5868, 0x82BAB310);
    ctx.r30.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kTextPage;
      ctx.r31.u64 += 12;
      ctx.r27.s64 = kTextPage - 14360;
      do {
        const auto row = fable2_ui_extract_external_pool_row(base, ctx.r31.u32 - 8);
        ctx.r5.u64 = ctx.r27.u64;
        ctx.r10.u64 = row.fields[3];
        ctx.r6.u64 = ctx.r30.u64;
        ctx.r9.u64 = row.fields[2];
        ctx.r4.u64 = 256;
        ctx.r8.u64 = row.fields[1];
        ctx.r3.u64 = ctx.r1.u64 + 80;
        ctx.r7.u64 = row.fields[0];
        Call(Serialize_82CA3EB8, 0x82BAB34C);
        EmitBuffer(ctx.r29.u64, 80, 0x82BAB390, 0x82BAB3A8);
        ++ctx.r30.u64;
        ctx.r31.u64 += 20;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r28.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    Leave(__restgprlr_26, 400);
  }

  void SerializeDetailed(uint32_t resume) const {
    ctx.r3.u64 = ctx.r1.u64 + 128;
    ctx.r4.u64 = 256;
    Call(Serialize_82CA3EB8, resume);
  }

  void PrintDetailedHeader() const {
    ctx.r20.s64 = -2093940736;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    EmitTitle(ctx.r30.u64, -14324, 38, 0x82BAB430, 0x82BAB44C);
    const auto summary =
        fable2_ui_detailed_pool_summary(base, ctx.r1.u32, ctx.r31.u8, ctx.r29.u8);
    ctx.r19.u64 = ctx.r29.u8;
    ctx.cr6.compare<uint32_t>(ctx.r19.u32, 0, ctx.xer);
    ctx.r5.s64 = kTextPage - 14248;
    ctx.r6.s64 = summary.label_b;
    ctx.r7.s64 = summary.label_a;
    ctx.r8.s64 = summary.bytes;
    ctx.r9.u64 = summary.items;
    ctx.r10.s64 = summary.available_kib;
    ctx.r11.u64 = summary.available;
    ctx.r31.u64 = summary.category;
    ctx.xer.ca = summary.carried;
    SerializeDetailed(0x82BAB4EC);
    EmitBuffer(ctx.r30.u64, 128, 0x82BAB530, 0x82BAB588);
    EmitTitle(ctx.r30.u64, -14180, 60, 0x82BAB550, 0x82BAB5A0);
    EmitTitle(ctx.r30.u64, -14112, 66, 0x82BAB570, 0x82BAB5B8);

    const auto totals = fable2_ui_detailed_pool_totals(base, ctx.r1.u32);
    ctx.r5.s64 = kTextPage - 14044;
    ctx.r6.s64 = totals.kib;
    ctx.r7.u64 = totals.values[1];
    ctx.r8.u64 = totals.values[2];
    ctx.r9.u64 = totals.values[3];
    ctx.r10.u64 = totals.values[4];
    ctx.r11.u64 = totals.values[0];
    ctx.xer.ca = totals.carried;
    SerializeDetailed(0x82BAB5E8);
    EmitBuffer(ctx.r30.u64, 128, 0x82BAB62C, 0x82BAB644);
  }

  bool IsLiveRow() const {
    ctx.r11.u64 = fable2_ui_detailed_pool_row_bytes(base, ctx.r27.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    return ctx.cr6.gt;
  }

  void PrintDetailedRow(uint64_t cursor, bool nested, uint32_t emit, uint32_t fallback) const {
    const auto row =
        fable2_ui_detailed_pool_row(base, ctx.r1.u32, static_cast<uint32_t>(cursor));
    ctx.r11.u64 = row.words[0];
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r6.u64 = cursor - 44;
    ctx.r7.s64 = row.kib;
    ctx.r8.u64 = row.words[1];
    ctx.r9.u64 = row.words[2];
    ctx.r10.u64 = row.words[3];
    ctx.xer.ca = row.carried;
    if (nested) ctx.r18.u64 = row.words[4];
    else {
      ctx.r31.u64 = row.words[4];
      ctx.r11.s64 = ctx.r11.s32 >> 10;
    }
    SerializeDetailed(nested ? 0x82BAB754 : 0x82BAB6B0);
    EmitBuffer(ctx.r30.u64, 128, emit, fallback);
  }

  void PrintDetailedPeaks() const {
    ctx.cr6.compare<uint32_t>(ctx.r19.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto sink = fable2_ui_diagnostic_sink(base, ctx.r30.u32, 0, false);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      ctx.r4.u64 = ctx.r23.u64;
      if (ctx.cr6.eq) {
        ctx.r11.u64 = sink.method;
        ctx.r3.u64 = 0;
        Dispatch(ctx.r11.u64, 0x82BAB93C);
      } else {
        ctx.r11.u64 = sink.vtable;
        ctx.r10.u64 = sink.method;
        ctx.r5.u64 = 44;
        ctx.r3.u64 = ctx.r30.u64;
        Dispatch(ctx.r10.u64, 0x82BAB7E8);
      }
      return;
    }

    for (const bool second : {false, true}) {
      const auto row = fable2_ui_diagnostic_peak_line(base, ctx.r1.u32, ctx.r29.u32, second);
      ctx.r5.u64 = second ? ctx.r22.u64 : ctx.r21.u64;
      ctx.r6.u64 = row.values[0];
      ctx.r7.u64 = row.values[1];
      ctx.r8.u64 = row.values[2];
      ctx.r9.u64 = row.values[3];
      ctx.r10.u64 = row.values[4];
      if (!second) {
        ctx.r17.u64 = row.values[5];
        ctx.r18.u64 = row.values[6];
      }
      ctx.r28.u64 = row.values[7];
      ctx.r31.u64 = row.values[8];
      ctx.r11.u64 = row.values[9];
      SerializeDetailed(second ? 0x82BAB8E0 : 0x82BAB838);
      EmitBuffer(ctx.r30.u64, 128, second ? 0x82BAB924 : 0x82BAB87C,
                 second ? 0x82BAB93C : 0x82BAB894);
    }
  }

  void PrintDetailedRows() const {
    ctx.r11.s64 = ctx.r10.s64 = ctx.r9.s64 = ctx.r8.s64 = kTextPage;
    ctx.r29.u64 = ctx.r1.u64 + 780;
    ctx.r25.u64 = ctx.r1.u64 + 1192;
    ctx.r27.u64 = ctx.r1.u64 + 532;
    ctx.r24.u64 = 5;
    ctx.r22.s64 = kTextPage - 13808;
    ctx.r21.s64 = kTextPage - 13896;
    ctx.r23.s64 = kTextPage - 13948;
    ctx.r26.s64 = kTextPage - 13988;
    do {
      if (IsLiveRow()) {
        PrintDetailedRow(ctx.r27.u64, false, 0x82BAB6F4, 0x82BAB70C);
        ctx.r31.u64 = ctx.r25.u64;
        ctx.r28.u64 = 12;
        do {
          if (IsLiveRow()) PrintDetailedRow(ctx.r31.u64, true, 0x82BAB798, 0x82BAB7B0);
          ctx.xer.ca = ctx.r28.u32 != 0;
          --ctx.r28.u64;
          ctx.cr0.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
          ctx.r31.u64 += 52;
        } while (!ctx.cr0.eq);
        PrintDetailedPeaks();
      }
      ctx.xer.ca = ctx.r24.u32 != 0;
      --ctx.r24.u64;
      ctx.cr0.compare<int32_t>(ctx.r24.s32, 0, ctx.xer);
      ctx.r27.u64 += 52;
      ctx.r25.u64 += 624;
      ctx.r29.u64 += 80;
    } while (!ctx.cr0.eq);
  }

  void PrintDetailedPoolReport() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_17, 0x82BAB3C8);
    ctx.r12.u64 = REX_LOAD_U64(ctx.r1.u32 - 4096);
    Frame(4400);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r11.u64 = 0;
    ctx.r5.u64 = 255;
    ctx.r4.u64 = 0;
    REX_STORE_U8(ctx.r1.u32 + 128, 0);
    ctx.r3.u64 = ctx.r1.u64 + 129;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BAB3F4);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r1.u64 + 384;
    Call(sub_82BAA9C0, 0x82BAB404);
    PrintDetailedHeader();
    PrintDetailedRows();
    Leave(__restgprlr_17, 4400);
  }

  void PrintAllPoolReports() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82BAADE0, 0x82BAB974);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BAB298, 0x82BAB97C);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r30.s64 = -2093940736;
    EmitTitle(ctx.r31.u64, -13720, 37, 0x82BAB9A4, 0x82BAB9E4);
    EmitTitle(ctx.r31.u64, -13680, 63, 0x82BAB9C4, 0x82BAB9FC);
    for (uint32_t section = 0; section < 4; ++section) {
      const auto mode = fable2_ui_diagnostic_mode(section);
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = mode.totals;
      ctx.r3.u64 = mode.counts;
      Call(sub_82BAB3C0, 0x82BABA0C + 16 * section);
    }
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)  \
  extern "C" REX_FUNC(symbol) {                \
    if (fable2::functrace::enabled()) {         \
      __imp__##symbol(ctx, base);              \
      return;                                 \
    }                                         \
    PoolReport{{ctx, base}}.operation();       \
  }
#include "RustUiPoolReport.inc"
#undef UI_ENTRY

#endif
