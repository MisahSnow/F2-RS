//! UI path components represented by a length followed by a byte buffer.

use crate::ui_pool::scan_pool_string;
use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct PathSearch {
    data: u32,
    separator: i32,
    last_decrement: i32,
    compared: i32,
    backslash_scan_byte: u8,
    final_scan_byte: u8,
    nonempty: bool,
    found_backslash: bool,
}

impl PathSearch {
    unsafe fn scan(&mut self, storage: RecordStorage, length: u16, needle: u8) -> Option<i32> {
        let (index, byte) = scan_pool_string(storage, self.data, length, needle);
        self.compared = i32::from(byte) - i32::from(needle);
        self.final_scan_byte = byte;
        if index < i32::from(length) - 1 {
            self.last_decrement = index;
        }
        (index >= 0).then_some(index)
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_path_separator(
    base: *mut u8,
    input: u32,
    extension: bool,
) -> PathSearch {
    let storage = RecordStorage(base);
    let length = storage.half(input, 4);
    let last = i32::from(length) - 1;
    let mut search = PathSearch {
        data: 0,
        separator: -1,
        last_decrement: if extension { last } else { i32::MIN },
        compared: last,
        backslash_scan_byte: 0,
        final_scan_byte: 0,
        nonempty: last >= 0,
        found_backslash: false,
    };
    if last < 0 {
        return search;
    }

    search.data = storage.word(input, 0);
    if extension {
        search.separator = search.scan(storage, length, b'.').unwrap_or(-1);
    } else if let Some(separator) = search.scan(storage, length, b'\\') {
        search.backslash_scan_byte = search.final_scan_byte;
        search.found_backslash = true;
        search.separator = separator;
        search.compared = separator + 1;
    } else {
        search.backslash_scan_byte = search.final_scan_byte;
        search.separator = search.scan(storage, length, b'/').unwrap_or(-1);
    }
    search
}

#[repr(C)]
pub struct ExtensionSlice {
    data: u32,
    length: u32,
    skip: u32,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_slice_extension(
    base: *mut u8,
    output: u32,
    separator: u32,
) -> ExtensionSlice {
    let storage = RecordStorage(base);
    let length = u32::from(storage.half(output, 4));
    let skip = (separator + 1).min(length);
    let count = length - skip;
    let data = storage.word(output, 0);
    storage.store_half(output, 4, count as u16);
    ExtensionSlice {
        data,
        length,
        skip,
        count,
    }
}
