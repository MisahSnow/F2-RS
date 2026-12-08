//! UI container operations and layout record storage.
//!
//! The ReXGlue boundary supplies the start of the mapped guest space.
//! Addresses wrap at 32 bits. The caller guarantees that the nodes and
//! fields visited by each operation are mapped and live.

use crate::ui_properties::{
    fable2_ui_change_counter, fable2_ui_read_property, fable2_ui_write_property,
};

#[repr(C, packed)]
#[derive(Clone, Copy)]
struct BigEndianWord(u64);

#[repr(C, packed)]
#[derive(Clone, Copy)]
struct BigEndianHalf(u16);

#[derive(Clone, Copy)]
pub(crate) struct RecordStorage(pub(crate) *mut u8);

impl RecordStorage {
    pub(crate) fn field(self, address: u32, offset: u32) -> *mut u8 {
        self.0
            .wrapping_add(crate::guest_memory::host_offset(address.wrapping_add(offset)))
    }

    pub(crate) unsafe fn word(self, address: u32, offset: u32) -> u32 {
        fable2_ui_read_property(self.field(address, offset), false)
    }

    pub(crate) unsafe fn half(self, address: u32, offset: u32) -> u16 {
        u16::from_be(
            self.field(address, offset)
                .cast::<BigEndianHalf>()
                .read_volatile()
                .0,
        )
    }

    pub(crate) unsafe fn store_half(self, address: u32, offset: u32, value: u16) {
        self.field(address, offset)
            .cast::<BigEndianHalf>()
            .write_volatile(BigEndianHalf(value.to_be()));
    }

    pub(crate) unsafe fn byte(self, address: u32, offset: u32) -> u8 {
        self.field(address, offset).read_volatile()
    }

    pub(crate) unsafe fn store(self, address: u32, offset: u32, value: u32) {
        fable2_ui_write_property(self.field(address, offset), value, false);
    }

    pub(crate) unsafe fn wide(self, address: u32, offset: u32) -> u64 {
        u64::from_be(
            self.field(address, offset)
                .cast::<BigEndianWord>()
                .read_volatile()
                .0,
        )
    }

    pub(crate) unsafe fn store_wide(self, address: u32, offset: u32, value: u64) {
        self.field(address, offset)
            .cast::<BigEndianWord>()
            .write_volatile(BigEndianWord(value.to_be()));
    }
}

#[repr(C)]
pub struct AppendResult {
    /// Last field checked before inserting or rejecting the node.
    pub(crate) tested: u32,
    owner: u32,
    pub(crate) previous_tail: u32,
    pub(crate) tail_after_link: u32,
    count: u64,
    owner_was_set: bool,
    pub(crate) used_existing_tail: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_link(
    base: *mut u8,
    list: u32,
    node: u32,
    link: u32,
    maintain_count: bool,
) -> AppendResult {
    let storage = RecordStorage(base);
    let mut result = AppendResult {
        tested: 0,
        owner: 0,
        previous_tail: 0,
        tail_after_link: 0,
        count: 0,
        owner_was_set: false,
        used_existing_tail: false,
    };
    if maintain_count {
        result.count = fable2_ui_change_counter(storage.field(list, 8), 1).current;
    }
    let link_address = node.wrapping_add(link);
    result.owner = storage.word(link_address, 8);
    if result.owner != 0 {
        result.tested = result.owner;
        result.owner_was_set = true;
        return result;
    }
    for offset in [4, 0] {
        result.tested = storage.word(link_address, offset);
        if result.tested != 0 {
            return result;
        }
    }

    storage.store(link_address, 8, list);
    result.tested = storage.word(list, 0);
    if result.tested == 0 {
        storage.store(link_address, 4, 0);
        storage.store(link_address, 0, 0);
        storage.store(list, 0, node);
    } else {
        result.previous_tail = storage.word(list, 4);
        storage.store(link_address, 0, 0);
        storage.store(link_address, 4, result.previous_tail);
        result.tail_after_link = storage.word(list, 4);
        storage.store(result.tail_after_link, link, node);
        result.used_existing_tail = true;
    }
    storage.store(list, 4, node);
    result
}

#[repr(C)]
pub struct UnlinkResult {
    pub(crate) owner: u32,
    pub(crate) previous: u32,
    next: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_unlink_node(
    base: *mut u8,
    list: u32,
    node: u32,
    link: u32,
) -> UnlinkResult {
    let storage = RecordStorage(base);
    let address = node.wrapping_add(link);
    let owner = storage.word(address, 8);
    if owner != list {
        return UnlinkResult {
            owner,
            previous: 0,
            next: 0,
        };
    }
    let previous = storage.word(address, 4);
    let next = storage.word(address, 0);
    match (previous, next) {
        (0, 0) => {
            storage.store(list, 0, 0);
            storage.store(list, 4, 0);
        }
        (0, next) => {
            storage.store(list, 0, next);
            storage.store(next, link.wrapping_add(4), 0);
        }
        (previous, 0) => {
            storage.store(list, 4, previous);
            storage.store(previous, link, 0);
        }
        (previous, next) => {
            storage.store(previous, link, next);
            storage.store(next, link.wrapping_add(4), previous);
        }
    }
    for offset in [4, 0, 8] {
        storage.store(address, offset, 0);
    }
    UnlinkResult {
        owner,
        previous,
        next,
    }
}

#[repr(C)]
pub struct RotationResult {
    pub(crate) pivot: u32,
    pub(crate) parent: u32,
    pub(crate) previous_child: u32,
}

pub(crate) struct RotatedLinks {
    pub(crate) result: RotationResult,
    pub(crate) transferred: u32,
    pub(crate) transferred_nil: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rotate_tree(
    base: *mut u8,
    tree: u32,
    node: u32,
    nil_flag: u32,
    left: bool,
) -> RotationResult {
    rotate_tree(RecordStorage(base), tree, node, nil_flag, left).result
}

pub(crate) unsafe fn rotate_tree(
    storage: RecordStorage,
    tree: u32,
    node: u32,
    nil_flag: u32,
    left: bool,
) -> RotatedLinks {
    let promoted_side = if left { 8 } else { 0 };
    let demoted_side = 8 - promoted_side;
    let pivot = storage.word(node, promoted_side);
    let transferred = storage.word(pivot, demoted_side);
    storage.store(node, promoted_side, transferred);
    // This reload preserves the write order when an embedded link aliases a field.
    let subtree = storage.word(pivot, demoted_side);
    let transferred_nil = storage.byte(subtree, nil_flag);
    if transferred_nil == 0 {
        storage.store(subtree, 4, node);
    }
    let previous_parent = storage.word(node, 4);
    storage.store(pivot, 4, previous_parent);

    let root = storage.word(tree, 4);
    let root_child = storage.word(root, 4);
    let (parent, previous_child, slot) = if root_child == node {
        (root, root_child, 4)
    } else {
        let parent = storage.word(node, 4);
        let inner_child = storage.word(parent, demoted_side);
        let slot = if inner_child == node {
            demoted_side
        } else {
            promoted_side
        };
        (parent, inner_child, slot)
    };
    storage.store(parent, slot, pivot);
    storage.store(pivot, demoted_side, node);
    storage.store(node, 4, pivot);
    RotatedLinks {
        result: RotationResult {
            pivot,
            parent,
            previous_child,
        },
        transferred,
        transferred_nil,
    }
}

#[repr(C)]
pub struct RecordComparison {
    matched: u32,
    difference: i32,
    right_byte: u32,
    left_word: u32,
    right_word: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_compare_records(
    base: *mut u8,
    left: u32,
    right: u32,
) -> RecordComparison {
    let storage = RecordStorage(base);
    let mut last_right = 0;
    for offset in 0..12 {
        let a = storage.byte(left, offset);
        let b = storage.byte(right, offset);
        last_right = b;
        if a != b {
            return RecordComparison {
                matched: offset,
                difference: i32::from(a) - i32::from(b),
                right_byte: u32::from(b),
                left_word: 0,
                right_word: 0,
            };
        }
    }
    RecordComparison {
        matched: 12,
        difference: 0,
        right_byte: u32::from(last_right),
        left_word: storage.word(left, 12),
        right_word: storage.word(right, 12),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_vector(field: *mut u8, lanes: *const u8) {
    let mut bytes = lanes.cast::<[u8; 16]>().read();
    bytes.reverse();
    field.cast::<[u8; 16]>().write(bytes);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_vector(source: *const u8, target: *mut u8, lanes: *mut u8) {
    let bytes = source.cast::<[u8; 16]>().read();
    let mut host = bytes;
    host.reverse();
    lanes.cast::<[u8; 16]>().write(host);
    target.cast::<[u8; 16]>().write(bytes);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_float(field: *const u8) -> f64 {
    fable2_ui_expand_float(fable2_ui_read_property(field, false))
}

#[no_mangle]
pub extern "C" fn fable2_ui_expand_float(bits: u32) -> f64 {
    f64::from(f32::from_bits(bits))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_float(field: *mut u8, value: f64) {
    fable2_ui_write_property(field, (value as f32).to_bits(), false);
}

#[no_mangle]
pub extern "C" fn fable2_ui_float_bits(value: f64) -> u32 {
    (value as f32).to_bits()
}

#[repr(C)]
pub struct FindRecord {
    index: u64,
    address: u64,
    tested: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_record(
    base: *mut u8,
    first: u32,
    count: u32,
    key: u32,
) -> FindRecord {
    let storage = RecordStorage(base);
    let mut address = u64::from(first);
    let mut tested = 0;
    for index in 0..count {
        tested = storage.word(address as u32, 0);
        if tested == key {
            return FindRecord {
                index: u64::from(index),
                address,
                tested,
            };
        }
        address += 16;
    }
    FindRecord {
        index: u64::from(count),
        address,
        tested,
    }
}

#[repr(C)]
pub struct FindLink {
    node: u64,
    start: u64,
    tested: u32,
    tested_key: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_link(
    base: *mut u8,
    list: u32,
    key: u32,
    mut start: u64,
) -> FindLink {
    let storage = RecordStorage(base);
    let mut tested = 0;
    let mut tested_key = start as u32 == 0;
    if tested_key {
        start = u64::from(storage.word(list, 8));
        tested = storage.word(start as u32, 0);
        if tested == key {
            return FindLink {
                node: start,
                start,
                tested,
                tested_key: true,
            };
        }
    }
    let mut node = storage.word(start as u32, 20);
    while node != 0 {
        tested_key = true;
        tested = storage.word(node, 0);
        if tested == key {
            return FindLink {
                node: u64::from(node),
                start,
                tested,
                tested_key: true,
            };
        }
        node = storage.word(node, 16);
    }
    FindLink {
        node: 0,
        start,
        tested,
        tested_key,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_record_words(base: *mut u8, start: u32, count: u32) {
    let storage = RecordStorage(base);
    for i in 0..count {
        storage.store(start, i * 4, 0);
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_lookup_code_valid(index: i32) -> bool {
    (0..=145).contains(&index)
}

#[no_mangle]
pub extern "C" fn fable2_ui_format_pair_offset(index: u32, has_header: bool) -> u64 {
    if has_header {
        u64::from(index.wrapping_mul(8)) + 68
    } else {
        u64::from(index.wrapping_add(4).wrapping_mul(8))
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_layout_table(base: *mut u8, address: u32) {
    let storage = RecordStorage(base);
    // These defaults are numeric layout fields supplied by the UI runtime.
    for (offset, value) in [
        (4, 50),
        (8, 4),
        (16, 4),
        (20, 50),
        (0, 0),
        (24, 6),
        (28, 32768),
        (12, 24576),
        (36, 80),
        (44, 8),
        (32, 262144),
        (40, 6),
        (48, 2),
        (52, 2),
    ] {
        storage.store(address, offset, value);
    }
    fable2_ui_write_property(storage.field(address, 56), 0, true);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_half(field: *const u8) -> u16 {
    #[repr(C, packed)]
    struct BigEndianHalf(u16);
    u16::from_be(field.cast::<BigEndianHalf>().read_volatile().0)
}

#[no_mangle]
pub extern "C" fn fable2_ui_bounded_float(value: f64, bound: f64, is_lower: bool) -> bool {
    if is_lower {
        value < bound
    } else {
        value > bound
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_record(
    base: *mut u8,
    cursor: u32,
    data: u32,
    kind: u32,
    write_data: bool,
) {
    let storage = RecordStorage(base);
    if write_data {
        storage.store(cursor, 0, data);
    }
    storage.store(cursor, 4, kind);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_release_descriptor(
    field: *mut u8,
    base_descriptor: u32,
    mode: u32,
) -> bool {
    fable2_ui_write_property(field, base_descriptor, false);
    mode & 1 != 0
}

#[repr(C)]
pub struct TextComparison {
    right_advance: u64,
    difference: i32,
    right_byte: u32,
    stopped_at_null: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_compare_text(
    base: *mut u8,
    left: u32,
    right: u32,
) -> TextComparison {
    let storage = RecordStorage(base);
    let mut offset = 0u64;
    loop {
        let a = storage.byte(left, offset as u32);
        let b = storage.byte(right, offset as u32);
        let difference = i32::from(a) - i32::from(b);
        if a == 0 || difference != 0 {
            return TextComparison {
                right_advance: offset + u64::from(a != 0),
                difference,
                right_byte: u32::from(b),
                stopped_at_null: a == 0,
            };
        }
        offset += 1;
    }
}

#[repr(C)]
pub struct TreeSearch {
    pub(crate) candidate: u32,
    nil_flag: u32,
    key: u32,
    visited_nodes: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_tree_bound(
    base: *mut u8,
    head: u32,
    token: u32,
    flag_offset: u32,
    upper: bool,
) -> TreeSearch {
    let storage = RecordStorage(base);
    let mut candidate = head;
    let mut node = storage.word(head, 4);
    let first_flag = storage.byte(node, flag_offset);
    if first_flag != 0 {
        return TreeSearch {
            candidate,
            nil_flag: u32::from(first_flag),
            key: 0,
            visited_nodes: false,
        };
    }
    let key = storage.word(token, 0);
    loop {
        let node_key = storage.word(node, 12);
        if node_key < key || (upper && node_key == key) {
            node = storage.word(node, 8);
        } else {
            candidate = node;
            node = storage.word(node, 0);
        }
        let nil = storage.byte(node, flag_offset);
        if nil != 0 {
            return TreeSearch {
                candidate,
                nil_flag: u32::from(nil),
                key,
                visited_nodes: true,
            };
        }
    }
}

#[repr(C)]
pub struct QuotaDebit {
    grant: u64,
    remainder: u64,
    second_capacity: u64,
    second_taken: u64,
    used_before: u64,
    used_after: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_debit_quota(
    base: *mut u8,
    quota: u32,
    request: u64,
) -> QuotaDebit {
    let storage = RecordStorage(base);
    let first_capacity = u64::from(storage.word(quota, 68));
    let second_capacity = u64::from(storage.word(quota, 72));
    let first_taken = if (request as u32) < first_capacity as u32 {
        request
    } else {
        first_capacity
    };
    let remainder = request.wrapping_sub(first_taken);
    let second_taken = if (remainder as u32) < second_capacity as u32 {
        remainder
    } else {
        second_capacity
    };
    storage.store(quota, 68, first_capacity.wrapping_sub(first_taken) as u32);
    let used_before = u64::from(storage.word(quota, 76));
    let grant = first_taken.wrapping_add(second_taken);
    let used_after = used_before.wrapping_add(grant);
    storage.store(quota, 72, second_capacity.wrapping_sub(second_taken) as u32);
    storage.store(quota, 76, used_after as u32);
    QuotaDebit {
        grant,
        remainder,
        second_capacity,
        second_taken,
        used_before,
        used_after,
    }
}

#[repr(C)]
pub struct QuotaCredit {
    accepted: u64,
    available: u64,
    unused: u64,
    used_before: u64,
    first_before: u64,
    first_after: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_credit_quota(
    base: *mut u8,
    quota: u32,
    request: u64,
) -> QuotaCredit {
    let storage = RecordStorage(base);
    let used_before = u64::from(storage.word(quota, 76));
    let accepted = if (request as u32) > used_before as u32 {
        used_before
    } else {
        request
    };
    let capacity = u64::from(storage.word(quota, 64));
    let second = u64::from(storage.word(quota, 72));
    let available = capacity.wrapping_sub(second);
    let (second_increase, unused) = if available as u32 >= accepted as u32 {
        (accepted, 0)
    } else {
        (available, accepted.wrapping_sub(available))
    };
    storage.store(quota, 72, second.wrapping_add(second_increase) as u32);
    let first_before = u64::from(storage.word(quota, 68));
    let used_before = u64::from(storage.word(quota, 76));
    let first_after = first_before.wrapping_add(unused);
    storage.store(quota, 68, first_after as u32);
    storage.store(quota, 76, used_before.wrapping_sub(accepted) as u32);
    QuotaCredit {
        accepted,
        available,
        unused,
        used_before,
        first_before,
        first_after,
    }
}
