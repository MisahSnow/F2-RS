//! Traversal and range management for ordered UI containers.

use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct IteratorMove {
    bound: u32,
    cursor: u32,
    scratch_link: u32,
    compared_left: u32,
    compared_right: u32,
    traps: u32,
    evaluated_scratch_link: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_move_iterator(
    base: *mut u8,
    iterator: u32,
    nil_offset: u32,
    backwards: bool,
) -> IteratorMove {
    let storage = RecordStorage(base);
    let has_owner = storage.word(iterator, 0) != 0;
    let node = storage.word(iterator, 4);
    let nil = u32::from(storage.byte(node, nil_offset));
    let mut result = IteratorMove {
        bound: node,
        cursor: nil,
        scratch_link: 0,
        compared_left: nil,
        compared_right: 0,
        traps: u32::from(!has_owner),
        evaluated_scratch_link: false,
    };

    if nil != 0 {
        if backwards {
            let last = storage.word(node, 8);
            storage.store(iterator, 4, last);
            result.bound = last;
            result.cursor = u32::from(storage.byte(last, nil_offset));
            result.compared_left = result.cursor;
            result.traps += u32::from(result.cursor != 0);
        } else {
            result.traps += 1;
        }
        return result;
    }

    let side = if backwards { 0 } else { 8 };
    let opposite = 8 - side;
    let mut inside = storage.word(node, side);
    let inside_nil = u32::from(storage.byte(inside, nil_offset));
    result.evaluated_scratch_link = true;
    result.scratch_link = inside_nil;
    if inside_nil == 0 {
        loop {
            let child = storage.word(inside, opposite);
            let flag = u32::from(storage.byte(child, nil_offset));
            if flag != 0 {
                storage.store(iterator, 4, inside);
                result.bound = child;
                result.cursor = inside;
                result.scratch_link = flag;
                result.compared_left = flag;
                return result;
            }
            inside = child;
        }
    }

    let mut parent = storage.word(node, 4);
    loop {
        let flag = u32::from(storage.byte(parent, nil_offset));
        result.cursor = flag;
        result.compared_left = flag;
        result.compared_right = 0;
        if flag != 0 {
            break;
        }

        let cursor = storage.word(iterator, 4);
        let parent_child = storage.word(parent, side);
        result.cursor = cursor;
        result.scratch_link = parent_child;
        result.compared_left = cursor;
        result.compared_right = parent_child;
        if cursor != parent_child {
            break;
        }
        storage.store(iterator, 4, parent);
        parent = storage.word(parent, 4);
    }

    result.bound = parent;
    if backwards {
        result.cursor = storage.word(iterator, 4);
        result.scratch_link = u32::from(storage.byte(result.cursor, nil_offset));
        result.compared_left = result.scratch_link;
        result.compared_right = 0;
        if result.scratch_link != 0 {
            result.traps += 1;
            return result;
        }
    }
    storage.store(iterator, 4, parent);
    result
}

#[repr(C)]
pub struct TreeExtent {
    sentinel: u32,
    first_in_tree: u32,
    first_owner: u32,
    first: u32,
    last_owner: u32,
    last: u32,
    whole_tree: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_tree_extent(
    base: *mut u8,
    tree: u32,
    first: u64,
    last: u64,
) -> TreeExtent {
    let storage = RecordStorage(base);
    let sentinel = storage.word(tree, 4);
    let first_in_tree = storage.word(sentinel, 0);
    TreeExtent {
        sentinel,
        first_in_tree,
        first_owner: (first >> 32) as u32,
        first: first as u32,
        last_owner: (last >> 32) as u32,
        last: last as u32,
        whole_tree: first as u32 == first_in_tree && last as u32 == sentinel,
    }
}

#[repr(C)]
pub struct CursorRange {
    owner: u32,
    node: u32,
    valid: bool,
    exhausted: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_cursor_range(
    base: *mut u8,
    cursor: u32,
    owner: u32,
    end: u32,
) -> CursorRange {
    let storage = RecordStorage(base);
    let cursor_owner = storage.word(cursor, 0);
    let node = storage.word(cursor, 4);
    CursorRange {
        owner: cursor_owner,
        node,
        valid: cursor_owner != 0 && cursor_owner == owner,
        exhausted: node == end,
    }
}

#[repr(C)]
pub struct EraseKeyBounds {
    first: u64,
    last: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_erase_key_bounds(
    base: *mut u8,
    range: u32,
    count: u32,
) -> EraseKeyBounds {
    let storage = RecordStorage(base);
    storage.store(count, 0, 0);
    #[repr(C, packed)]
    struct IteratorWord(u64);
    let last = storage
        .field(range, 8)
        .cast::<IteratorWord>()
        .read_volatile()
        .0;
    let first = storage
        .field(range, 0)
        .cast::<IteratorWord>()
        .read_volatile()
        .0;
    EraseKeyBounds {
        first: u64::from_be(first),
        last: u64::from_be(last),
    }
}

#[repr(C)]
pub struct InsertSearch {
    parent: u32,
    query: u32,
    tested_key: u32,
    sentinel: u32,
    chose_left: bool,
    searched: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_insert_position(
    base: *mut u8,
    tree: u32,
    key: u32,
    nil_offset: u32,
) -> InsertSearch {
    let storage = RecordStorage(base);
    let mut parent = storage.word(tree, 4);
    let mut node = storage.word(parent, 4);
    let mut sentinel = u32::from(storage.byte(node, nil_offset));
    let searched = sentinel == 0;
    let query = if searched { storage.word(key, 0) } else { 0 };
    let mut tested_key = 0;
    let mut chose_left = true;
    while sentinel == 0 {
        tested_key = storage.word(node, 12);
        parent = node;
        chose_left = query < tested_key;
        node = storage.word(parent, if chose_left { 0 } else { 8 });
        sentinel = u32::from(storage.byte(node, nil_offset));
    }
    InsertSearch {
        parent,
        query,
        tested_key,
        sentinel,
        chose_left,
        searched,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_accept_insert_position(node_key: u32, key: u32) -> bool {
    node_key < key
}

#[repr(C)]
pub struct InsertResult {
    owner: u32,
    node: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_insert_result(
    base: *mut u8,
    output: u32,
    result: u32,
) -> InsertResult {
    let storage = RecordStorage(base);
    storage.field(output, 8).write_volatile(1);
    let owner = storage.word(result, 0);
    let node = storage.word(result, 4);
    storage.store(output, 0, owner);
    storage.store(output, 4, node);
    InsertResult { owner, node }
}

#[repr(C)]
pub struct TextNodeFields {
    x: f64,
    y: f64,
    copied: [u32; 7],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_text_tree_node(
    base: *mut u8,
    node: u32,
    first: u32,
    parent: u32,
    last: u32,
    value: u32,
    color: u8,
) -> TextNodeFields {
    let storage = RecordStorage(base);
    storage.store(node, 0, first);
    storage.store(node, 4, parent);
    storage.store(node, 8, last);
    storage.store(node, 12, storage.word(value, 0));
    storage.store(node, 16, (-2113863680i32 - 22244) as u32);

    let x = storage.word(value, 8);
    storage.store(node, 20, x);
    let y = storage.word(value, 12);
    storage.store(node, 24, y);
    let mut copied = [0; 7];
    for (index, output) in copied[..6].iter_mut().enumerate() {
        let offset = index as u32 * 4;
        *output = storage.word(value, 16 + offset);
        storage.store(node, 28 + offset, *output);
    }
    let flags = storage.byte(value, 40);
    storage.field(node, 52).write_volatile(flags);
    storage.field(node, 56).write_volatile(color);
    storage.field(node, 57).write_volatile(0);
    copied[6] = u32::from(flags);
    TextNodeFields {
        x: f64::from(f32::from_bits(x)),
        y: f64::from(f32::from_bits(y)),
        copied,
    }
}

#[repr(C)]
pub struct InsertBalance {
    sentinel: u32,
    color_before: u8,
    changed_scratch: bool,
    r4: u32,
    r6: u32,
    r7: u32,
    r8: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_link_text_tree_node(
    base: *mut u8,
    tree: u32,
    new_node: u32,
    parent: u32,
    left: bool,
) -> InsertBalance {
    link_tree_node(
        base,
        tree,
        new_node,
        parent,
        left,
        57,
        None,
        std::ptr::null_mut(),
    )
}

type InnerRotation = unsafe extern "C" fn(*mut std::ffi::c_void, u32, u32, u32, bool);

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_link_registry_tree_node(
    base: *mut u8,
    tree: u32,
    new_node: u32,
    parent: u32,
    left: bool,
    nil: u32,
    rotate: Option<InnerRotation>,
    guest: *mut std::ffi::c_void,
) -> InsertBalance {
    link_tree_node(base, tree, new_node, parent, left, nil, rotate, guest)
}

unsafe fn link_tree_node(
    base: *mut u8,
    tree: u32,
    new_node: u32,
    parent: u32,
    left: bool,
    nil: u32,
    inner_rotation: Option<InnerRotation>,
    guest: *mut std::ffi::c_void,
) -> InsertBalance {
    let storage = RecordStorage(base);
    let count = storage.word(tree, 8);
    let head = storage.word(tree, 4);
    storage.store(tree, 8, count.wrapping_add(1));
    if parent == head {
        storage.store(head, 4, new_node);
        storage.store(storage.word(tree, 4), 0, new_node);
        storage.store(storage.word(tree, 4), 8, new_node);
    } else {
        let side = if left { 0 } else { 8 };
        storage.store(parent, side, new_node);
        let head = storage.word(tree, 4);
        if parent == storage.word(head, side) {
            storage.store(head, side, new_node);
        }
    }

    let color = nil - 1;
    let mut scratch = InsertBalance {
        sentinel: 0,
        color_before: 0,
        changed_scratch: false,
        r4: 0,
        r6: 0,
        r7: 0,
        r8: 0,
    };
    let mut child = new_node;
    loop {
        let parent = storage.word(child, 4);
        let parent_color = storage.byte(parent, color);
        if parent_color != 0 {
            scratch.color_before = parent_color;
            break;
        }

        // The parent is red. Recolor a red uncle, or rotate the pair so that
        // the parent can take the grandparent's place.
        let grandparent = storage.word(parent, 4);
        let parent_on_left = parent == storage.word(grandparent, 0);
        let other_side = if parent_on_left { 8 } else { 0 };
        let uncle = storage.word(grandparent, other_side);
        scratch.changed_scratch = true;
        scratch.r4 = parent;
        if storage.byte(uncle, color) == 0 {
            storage.field(parent, color).write_volatile(1);
            storage.field(uncle, color).write_volatile(1);
            let parent = storage.word(child, 4);
            let grandparent = storage.word(parent, 4);
            storage.field(grandparent, color).write_volatile(0);
            scratch.r8 = parent;
            scratch.r7 = grandparent;
            scratch.r6 = storage.word(child, 4);
            child = storage.word(scratch.r6, 4);
        } else {
            if child == storage.word(parent, other_side) {
                child = parent;
                if let Some(rotate) = inner_rotation {
                    rotate(guest, parent, uncle, child, parent_on_left);
                } else {
                    crate::ui_records::rotate_tree(storage, tree, child, nil, parent_on_left);
                }
            }
            let parent = storage.word(child, 4);
            storage.field(parent, color).write_volatile(1);
            let grandparent = storage.word(storage.word(child, 4), 4);
            storage.field(grandparent, color).write_volatile(0);
            let rotated = crate::ui_records::rotate_tree(
                storage,
                tree,
                storage.word(storage.word(child, 4), 4),
                nil,
                !parent_on_left,
            );
            scratch.r6 = u32::from(rotated.transferred_nil);
            scratch.r7 = rotated.transferred;
            scratch.r8 = rotated.result.previous_child;
        }
    }
    scratch.sentinel = storage.word(tree, 4);
    scratch
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_blacken_text_tree_root(base: *mut u8, sentinel: u32) -> u32 {
    fable2_ui_blacken_registry_tree_root(base, sentinel, 56)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_blacken_registry_tree_root(
    base: *mut u8,
    sentinel: u32,
    color: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let root = storage.word(sentinel, 4);
    storage.field(root, color).write_volatile(1);
    root
}

const KEY_TREE: u32 = 0x8333_49d4;
const KEY_NODE_COLOR: u32 = 16;
const KEY_NODE_NIL: u32 = 17;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_key_tree_node(
    base: *mut u8,
    node: u32,
    parent: u32,
    head: u32,
    value: u32,
) -> u32 {
    let key = fable2_ui_init_registry_node(base, node, parent, head, value);
    let storage = RecordStorage(base);
    storage.field(node, KEY_NODE_COLOR).write_volatile(0);
    storage.field(node, KEY_NODE_NIL).write_volatile(0);
    key
}

#[repr(C)]
pub struct RegisteredKey {
    owner: u64,
    found: u32,
    head: u32,
    inspected: u32,
    changed_inspected: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_registered_key(
    base: *mut u8,
    stack: u64,
    key_address: u32,
    cursor: u32,
) -> RegisteredKey {
    let storage = RecordStorage(base);
    let head = storage.word(KEY_TREE, 4);
    let mut node = storage.word(head, 4);
    let mut candidate = head;
    let mut inspected = 0;
    let changed_inspected = storage.byte(node, KEY_NODE_NIL) == 0;
    if changed_inspected {
        let key = storage.word(key_address, 0);
        loop {
            let node_key = storage.word(node, 12);
            node = if node_key < key {
                storage.word(node, 8)
            } else {
                candidate = node;
                storage.word(node, 0)
            };
            inspected = u32::from(storage.byte(node, KEY_NODE_NIL));
            if inspected != 0 {
                break;
            }
        }
    }

    let head = storage.word(KEY_TREE, 4);
    let mut scratch = stack.wrapping_sub(16);
    storage.store(scratch as u32, 4, candidate);
    storage.store(scratch as u32, 0, KEY_TREE);
    let mut found = false;
    if candidate != head {
        let key = storage.word(key_address, 0);
        inspected = storage.word(candidate, 12);
        found = inspected <= key;
    }
    if !found {
        scratch = stack.wrapping_sub(8);
        storage.store(scratch as u32, 4, head);
        storage.store(scratch as u32, 0, KEY_TREE);
    }
    let owner = storage.word(scratch as u32, 0);
    let found = storage.word(scratch as u32, 4);
    storage.store(cursor, 0, owner);
    storage.store(cursor, 4, found);
    RegisteredKey {
        owner: u64::from(owner),
        found,
        head,
        inspected,
        changed_inspected,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_registry_node(
    base: *mut u8,
    node: u32,
    parent: u32,
    head: u32,
    source: u32,
) -> u32 {
    let storage = RecordStorage(base);
    storage.store(node, 0, head);
    storage.store(node, 4, parent);
    storage.store(node, 8, head);
    let key = storage.word(source, 0);
    storage.store(node, 12, key);
    key
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_registry_node(
    base: *mut u8,
    node: u32,
    source: u32,
    nil: u32,
) {
    let storage = RecordStorage(base);
    if nil == 25 {
        storage.store(node, 20, storage.word(source, 8));
    }
    storage.field(node, nil - 1).write_volatile(0);
    storage.field(node, nil).write_volatile(0);
}

#[repr(u8)]
enum HintPosition {
    BeforeFirst,
    AfterLast,
    BeforeNode,
    AfterNode,
    Search,
}

#[repr(C)]
pub struct InsertHint {
    head: u32,
    first: u32,
    key: u32,
    boundary: u32,
    parent: u32,
    position: HintPosition,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_classify_insert_hint(
    base: *mut u8,
    tree: u32,
    node: u32,
    value: u32,
) -> InsertHint {
    let storage = RecordStorage(base);
    let head = storage.word(tree, 4);
    let first = storage.word(head, 0);
    let key = storage.word(value, 0);
    let parent = if node != first && node == head {
        storage.word(head, 8)
    } else {
        node
    };
    let boundary = storage.word(parent, 12);
    let position = if node == first {
        if key < boundary {
            HintPosition::BeforeFirst
        } else {
            HintPosition::Search
        }
    } else if node == head {
        if boundary < key {
            HintPosition::AfterLast
        } else {
            HintPosition::Search
        }
    } else if key < boundary {
        HintPosition::BeforeNode
    } else if key > boundary {
        HintPosition::AfterNode
    } else {
        HintPosition::Search
    };
    InsertHint {
        head,
        first,
        key,
        boundary,
        parent,
        position,
    }
}

#[repr(C)]
pub struct HintNeighbor {
    key: u32,
    link: u32,
    nil: u32,
    valid: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_resolve_insert_hint(
    base: *mut u8,
    hint: u32,
    neighbor: u32,
    head: u32,
    key: u32,
    nil: u32,
    before: bool,
) -> HintNeighbor {
    let storage = RecordStorage(base);
    let compare_key = before || neighbor != head;
    let boundary = if compare_key {
        storage.word(neighbor, 12)
    } else {
        0
    };
    let valid = if before {
        boundary < key
    } else {
        !compare_key || key < boundary
    };
    let link = if valid {
        storage.word(if before { neighbor } else { hint }, 8)
    } else {
        0
    };
    let nil = if valid {
        u32::from(storage.byte(link, nil))
    } else {
        0
    };
    HintNeighbor {
        key: boundary,
        link,
        nil,
        valid,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_cursor(
    base: *mut u8,
    output: u32,
    source: u32,
) -> InsertResult {
    let storage = RecordStorage(base);
    let owner = storage.word(source, 0);
    storage.store(output, 0, owner);
    let node = storage.word(source, 4);
    storage.store(output, 4, node);
    InsertResult { owner, node }
}

#[repr(C)]
pub struct RegistryErase {
    child: u32,
    parent: u32,
    r4: u32,
    r8: u32,
    r9: u32,
    r10: u32,
    r11: u32,
    compare_left: u32,
    compare_right: u32,
    changed_r4: bool,
    changed_r8: bool,
    removed_black: bool,
}

struct RegistryTree {
    storage: RecordStorage,
    tree: u32,
    nil: u32,
}

impl RegistryTree {
    unsafe fn link(&self, node: u32, side: u32) -> u32 {
        self.storage.word(node, side)
    }

    unsafe fn set_link(&self, node: u32, side: u32, link: u32) {
        self.storage.store(node, side, link);
    }

    unsafe fn nil_flag(&self, node: u32) -> u32 {
        u32::from(self.storage.byte(node, self.nil))
    }

    unsafe fn color(&self, node: u32) -> u8 {
        self.storage.byte(node, self.nil - 1)
    }

    unsafe fn set_color(&self, node: u32, color: u8) {
        self.storage.field(node, self.nil - 1).write_volatile(color);
    }

    unsafe fn head(&self) -> u32 {
        self.link(self.tree, 4)
    }

    unsafe fn replace_child(&self, old: u32, new: u32, parent: u32) -> u32 {
        let head = self.head();
        let root = self.link(head, 4);
        if root == old {
            self.set_link(head, 4, new);
            return root;
        }
        let first = self.link(parent, 0);
        self.set_link(parent, if first == old { 0 } else { 8 }, new);
        first
    }

    unsafe fn unlink(&self, old: u32, next: u32, cursor: &mut RegistryErase) {
        let left = self.link(old, 0);
        let right = self.link(old, 8);
        let original_parent = self.link(old, 4);
        if self.nil_flag(left) != 0 || self.nil_flag(right) != 0 || old == next {
            cursor.child = if self.nil_flag(left) != 0 || self.nil_flag(right) == 0 {
                right
            } else {
                left
            };
            cursor.parent = original_parent;
            if self.nil_flag(cursor.child) == 0 {
                self.set_link(cursor.child, 4, cursor.parent);
            }
            cursor.r10 = self.link(self.head(), 4);
            self.replace_child(old, cursor.child, cursor.parent);

            // Only single-child erasure can remove the minimum or maximum.
            for side in [0, 8] {
                let head = self.head();
                cursor.r9 = head;
                if self.link(head, side) == old {
                    let mut edge = cursor.child;
                    if self.nil_flag(edge) != 0 {
                        edge = cursor.parent;
                    } else {
                        let mut descend = self.link(edge, side);
                        loop {
                            cursor.r8 = self.nil_flag(descend);
                            cursor.changed_r8 = true;
                            if cursor.r8 != 0 {
                                break;
                            }
                            edge = descend;
                            descend = self.link(edge, side);
                        }
                    }
                    self.set_link(head, side, edge);
                    cursor.r10 = edge;
                }
            }
        } else {
            // The successor takes over both subtrees and the erased node's color.
            cursor.child = self.link(next, 8);
            self.set_link(left, 4, next);
            self.set_link(next, 0, left);
            if next == right {
                cursor.parent = next;
            } else {
                cursor.parent = self.link(next, 4);
                if self.nil_flag(cursor.child) == 0 {
                    self.set_link(cursor.child, 4, cursor.parent);
                }
                self.set_link(cursor.parent, 0, cursor.child);
                self.set_link(next, 8, right);
                self.set_link(right, 4, next);
            }
            self.replace_child(old, next, original_parent);
            self.set_link(next, 4, original_parent);
            let color = self.color(next);
            cursor.r10 = original_parent;
            cursor.r8 = u32::from(color);
            cursor.changed_r8 = true;
            cursor.r9 = u32::from(self.color(old));
            self.set_color(next, cursor.r9 as u8);
            self.set_color(old, color);
        }
    }

    unsafe fn rotate(&self, node: u32, left: bool, cursor: &mut RegistryErase) {
        let rotated = crate::ui_records::rotate_tree(self.storage, self.tree, node, self.nil, left);
        cursor.r4 = node;
        cursor.changed_r4 = true;
        cursor.r9 = rotated.result.previous_child;
        cursor.r10 = rotated.result.parent;
        cursor.r11 = rotated.result.pivot;
        cursor.compare_left = node;
        cursor.compare_right = cursor.r9;
    }

    unsafe fn repair_after_erase(&self, cursor: &mut RegistryErase) {
        loop {
            cursor.r11 = self.head();
            cursor.r10 = self.link(cursor.r11, 4);
            cursor.compare_left = cursor.child;
            cursor.compare_right = cursor.r10;
            if cursor.child == cursor.r10 {
                break;
            }
            cursor.r11 = u32::from(self.color(cursor.child));
            cursor.compare_left = cursor.r11;
            cursor.compare_right = 1;
            if cursor.r11 != 1 {
                break;
            }
            let parent = cursor.parent;
            let left = cursor.child == self.link(parent, 0);
            let (near, far) = if left { (0, 8) } else { (8, 0) };
            let mut sibling = self.link(parent, far);
            cursor.r10 = u32::from(self.color(sibling));
            if cursor.r10 == 0 {
                self.set_color(sibling, 1);
                self.set_color(parent, 0);
                self.rotate(parent, left, cursor);
                sibling = self.link(parent, far);
            }

            cursor.r10 = self.nil_flag(sibling);
            if cursor.r10 == 0 {
                let nearer_child = self.link(sibling, near);
                cursor.r9 = u32::from(self.color(nearer_child));
                let farther_child = self.link(sibling, far);
                if cursor.r9 == 1 && self.color(farther_child) == 1 {
                    cursor.r9 = 1;
                    self.set_color(sibling, 0);
                } else {
                    cursor.r9 = u32::from(self.color(farther_child));
                    if cursor.r9 == 1 {
                        self.set_color(nearer_child, 1);
                        self.set_color(sibling, 0);
                        self.rotate(sibling, !left, cursor);
                        sibling = self.link(parent, far);
                    }
                    self.set_color(sibling, self.color(parent));
                    self.set_color(parent, 1);
                    self.set_color(self.link(sibling, far), 1);
                    self.rotate(parent, left, cursor);
                    break;
                }
            }

            cursor.child = parent;
            cursor.parent = self.link(parent, 4);
        }
        self.set_color(cursor.child, 1);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_unlink_registry_tree_node(
    base: *mut u8,
    tree: u32,
    old: u32,
    next: u32,
    nil: u32,
) -> RegistryErase {
    let tree = RegistryTree {
        storage: RecordStorage(base),
        tree,
        nil,
    };
    let mut regs = RegistryErase {
        child: 0,
        parent: 0,
        r4: 0,
        r8: 0,
        r9: 0,
        r10: 0,
        r11: 0,
        compare_left: 0,
        compare_right: 1,
        changed_r4: false,
        changed_r8: false,
        removed_black: false,
    };
    tree.unlink(old, next, &mut regs);
    regs.r11 = u32::from(tree.color(old));
    regs.compare_left = regs.r11;
    regs.removed_black = regs.r11 == 1;
    if regs.removed_black {
        tree.repair_after_erase(&mut regs);
    }
    regs
}

#[repr(C)]
pub struct RegistryEraseResult {
    cursor: u64,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_registry_erase(
    base: *mut u8,
    tree: u32,
    output: u32,
    cursor_address: u32,
) -> RegistryEraseResult {
    let storage = RecordStorage(base);
    let count = storage.word(tree, 8);
    let cursor = storage.wide(cursor_address, 0);
    if count != 0 {
        storage.store(tree, 8, count - 1);
    }
    storage.store_wide(output, 0, cursor);
    RegistryEraseResult { cursor, count }
}
