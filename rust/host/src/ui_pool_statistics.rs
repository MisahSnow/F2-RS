//! Pool counter accumulation and selection of high-usage sizes.

use crate::ui_records::RecordStorage;

const COUNTER_ORDER: [u32; 16] = [16, 20, 24, 28, 48, 52, 56, 60, 0, 4, 8, 12, 32, 36, 40, 44];

#[repr(C)]
pub struct CounterMerge {
    sum: [u64; 16],
    before: [u32; 4],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_merge_pool_counters(
    base: *mut u8,
    destination: u32,
    source: u32,
) -> CounterMerge {
    let storage = RecordStorage(base);
    let mut original = [0; COUNTER_ORDER.len()];
    for index in 0..4 {
        original[index] = storage.word(destination, COUNTER_ORDER[index]);
    }
    let mut sum = [0; COUNTER_ORDER.len()];
    for (index, &offset) in COUNTER_ORDER.iter().enumerate() {
        sum[index] = u64::from(original[index]) + u64::from(storage.word(source, offset));
        let next = index + 1;
        // Later destination words are read just before the previous write.
        // Source words are loaded as each counter is used, including aliases.
        if (4..COUNTER_ORDER.len()).contains(&next) {
            original[next] = storage.word(destination, COUNTER_ORDER[next]);
        }
        storage.store(destination, offset, sum[index] as u32);
    }
    CounterMerge {
        sum,
        before: [original[12], original[13], original[14], original[15]],
    }
}

const SCORE_COUNT: u32 = 512;
const PEAK_COUNT: u32 = 10;

#[repr(C)]
pub struct PoolPeaks {
    scratch_offset: u32,
    scratch_score: u32,
    replacement_index: u32,
    previous_score: u32,
    has_source: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_select_pool_peaks(
    base: *mut u8,
    scores: u32,
    column: u32,
    result: u32,
) -> PoolPeaks {
    let storage = RecordStorage(base);
    storage.store(result, 0, 0);
    storage.store(result, 4, 0);
    let mut peaks = PoolPeaks {
        scratch_offset: 0,
        scratch_score: 0,
        replacement_index: 0,
        previous_score: 0,
        has_source: scores != 0,
    };
    if scores == 0 {
        return peaks;
    }
    for index in 0..SCORE_COUNT {
        let offset = column.wrapping_add(index * 4).wrapping_mul(4);
        let slot = peaks.replacement_index * 8;
        let previous = storage.word(result, slot + 4);
        peaks.previous_score = previous;
        let score = storage.word(scores, offset);
        peaks.scratch_offset = offset;
        peaks.scratch_score = score;
        if score as i32 > previous as i32 {
            storage.store(result, slot + 4, score);
            storage.store(result, slot, index);
            peaks.replacement_index = 0;
            for other in 1..PEAK_COUNT {
                peaks.scratch_offset = storage.word(result, other * 8 + 4);
                peaks.scratch_score = storage.word(result, peaks.replacement_index * 8 + 4);
                if (peaks.scratch_offset as i32) < peaks.scratch_score as i32 {
                    peaks.replacement_index = other;
                }
            }
        }
    }
    peaks
}

const POOL_ACCOUNTING: u32 = 0x8349_0000 + 28560;
const DEFAULT_POOL: u32 = 0x8349_0000 + 28564;
const DEFAULT_COUNTERS: u32 = 0x834c_0000 - 7176;
const DIAGNOSTIC_SINK: u32 = 0x8331_0000 + 19068;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_change_pool_accounting(base: *mut u8, bytes: i32) -> u64 {
    let storage = RecordStorage(base);
    let updated = i64::from(storage.word(POOL_ACCOUNTING, 0)) + i64::from(bytes);
    storage.store(POOL_ACCOUNTING, 0, updated as u32);
    updated as u64
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_default_diagnostic_pool(base: *mut u8) -> u32 {
    RecordStorage(base).word(DEFAULT_POOL, 0)
}

#[repr(C)]
pub struct DiagnosticSink {
    vtable: u32,
    method: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_diagnostic_sink(
    base: *mut u8,
    sink: u32,
    text: u32,
    measure: bool,
) -> DiagnosticSink {
    let storage = RecordStorage(base);
    if sink == 0 {
        return DiagnosticSink {
            vtable: 0,
            method: storage.word(DIAGNOSTIC_SINK, 0),
            bytes: 0,
        };
    }
    let mut bytes = 0u32;
    if measure {
        while storage.byte(text, bytes) != 0 {
            bytes = bytes.wrapping_add(1);
        }
    }
    let vtable = storage.word(sink, 0);
    let method = storage.word(vtable, 8);
    DiagnosticSink {
        vtable,
        method,
        bytes,
    }
}

#[repr(C)]
pub struct DiagnosticCounters {
    counts: [u32; 4],
    kib: [i64; 4],
    carried: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_diagnostic_counters(
    base: *mut u8,
    frame: u32,
    active: bool,
) -> DiagnosticCounters {
    let storage = RecordStorage(base);
    let offset = if active { 0 } else { 16 };
    let mut counts = [0; 4];
    let mut kib = [0; 4];
    for index in 0..4 {
        counts[index] = storage.word(frame, 112 + offset + index as u32 * 4);
        let bytes = storage.word(frame, 144 + offset + index as u32 * 4);
        kib[index] = i64::from(bytes as i32 / 1024);
    }
    storage.store(frame, 92, kib[1] as u32);
    storage.store(frame, 84, counts[0]);
    storage.store(frame, 100, counts[1]);
    let carried = (-1023..0).contains(&(storage.word(frame, 156 + offset) as i32));
    DiagnosticCounters {
        counts,
        kib,
        carried,
    }
}

#[repr(C)]
pub struct DiagnosticFootprint {
    before: u32,
    bytes: u64,
    kib: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_diagnostic_footprint(base: *mut u8) -> DiagnosticFootprint {
    let before = RecordStorage(base).word(POOL_ACCOUNTING, 0);
    let bytes = u64::from(before) + 10248;
    DiagnosticFootprint {
        before,
        bytes,
        kib: (bytes as u32) >> 10,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_default_diagnostic_counters() -> i64 {
    i64::from(DEFAULT_COUNTERS as i32)
}

const EXTERNAL_RECORDS: u32 = 0x8332_0000 - 20320;

#[repr(C)]
pub struct ExternalReport {
    base: i64,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_external_pool_report(base: *mut u8) -> ExternalReport {
    let storage = RecordStorage(base);
    ExternalReport {
        base: i64::from(EXTERNAL_RECORDS as i32),
        count: storage.word(EXTERNAL_RECORDS, 10244),
    }
}

#[repr(C)]
pub struct ExternalReportRow {
    fields: [u32; 4],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_extract_external_pool_row(
    base: *mut u8,
    record: u32,
) -> ExternalReportRow {
    let storage = RecordStorage(base);
    ExternalReportRow {
        fields: [0, 4, 8, 12].map(|offset| storage.word(record, offset)),
    }
}

#[repr(C)]
pub struct DetailedPoolSummary {
    label_a: i64,
    label_b: i64,
    category: u32,
    bytes: i64,
    items: u32,
    available: u64,
    available_kib: i64,
    carried: bool,
}

fn kib(bytes: u32) -> i64 {
    i64::from(bytes as i32 / 1024)
}

fn division_carried(bytes: u32) -> bool {
    (-1023..0).contains(&(bytes as i32))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_detailed_pool_summary(
    base: *mut u8,
    frame: u32,
    first: u8,
    second: u8,
) -> DetailedPoolSummary {
    let storage = RecordStorage(base);
    let bytes = storage.word(frame, 416);
    let items = storage.word(frame, 420);
    let pool = storage.word(DEFAULT_POOL, 0);
    let column = 2 + u32::from(first == 0);
    let available = u64::from(storage.word(pool, 1472 + (column + 8) * 4))
        + u64::from(storage.word(pool, 1472 + (column + 24) * 4));
    DetailedPoolSummary {
        label_a: -2112880640 - if first == 0 { 14276 } else { 14284 },
        label_b: -2112880640 - if second == 0 { 14260 } else { 14268 },
        category: (column + 8) * 4,
        bytes: kib(bytes),
        items,
        available,
        available_kib: kib(available as u32),
        carried: division_carried(bytes),
    }
}

#[repr(C)]
pub struct DetailedPoolTotals {
    values: [u32; 5],
    kib: i64,
    carried: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_detailed_pool_totals(
    base: *mut u8,
    frame: u32,
) -> DetailedPoolTotals {
    let storage = RecordStorage(base);
    let values = [468, 472, 476, 480, 484].map(|offset| storage.word(frame, offset));
    DetailedPoolTotals {
        values,
        kib: kib(values[0]),
        carried: division_carried(values[0]),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_detailed_pool_row_bytes(base: *mut u8, cursor: u32) -> u32 {
    RecordStorage(base).word(cursor, u32::MAX - 11)
}

#[repr(C)]
pub struct DetailedPoolRow {
    words: [u32; 5],
    kib: i64,
    carried: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_detailed_pool_row(
    base: *mut u8,
    frame: u32,
    cursor: u32,
) -> DetailedPoolRow {
    let storage = RecordStorage(base);
    let words = [-12_i32, -8, -4, 0, 4].map(|offset| storage.word(cursor, offset as u32));
    storage.store(frame, 84, words[4]);
    DetailedPoolRow {
        words,
        kib: kib(words[0]),
        carried: division_carried(words[0]),
    }
}

#[repr(C)]
pub struct DiagnosticPeakLine {
    values: [u32; 10],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_diagnostic_peak_line(
    base: *mut u8,
    frame: u32,
    cursor: u32,
    second: bool,
) -> DiagnosticPeakLine {
    let storage = RecordStorage(base);
    let start = cursor.wrapping_add(if second { 8 } else { (-32_i32) as u32 });
    let values = std::array::from_fn(|index| storage.word(start, index as u32 * 4));
    for index in 0..5 {
        storage.store(frame, 84 + index as u32 * 8, values[5 + index]);
    }
    DiagnosticPeakLine { values }
}

#[repr(C)]
pub struct DiagnosticMode {
    counts: bool,
    totals: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_diagnostic_mode(index: u32) -> DiagnosticMode {
    DiagnosticMode {
        counts: index & 1 != 0,
        totals: index & 2 != 0,
    }
}
