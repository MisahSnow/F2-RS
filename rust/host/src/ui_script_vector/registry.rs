//! Script registry lifetime, lookup, and trigger policy.

use super::{word_bytes, word_count, ScriptVector, Service, VectorAbi};

const LIST: u64 = 24;
const FIRST: u32 = 28;
const END: u32 = 32;
const LOCK: u64 = 40;
const QUERY: u32 = 80;
const GUARD: u64 = 88;
const INLINE_CAPACITY: u64 = 15;
const KEY: u32 = 112;
const KEY_DATA: u32 = KEY + 4;
const KEY_LEN: u32 = KEY + 20;
const KEY_CAPACITY: u32 = KEY + 24;

impl ScriptVector {
    unsafe fn trap_unless(&self, abi: &mut VectorAbi, condition: bool) -> Option<()> {
        if !condition {
            self.call(abi, Service::Trap, 22)?;
        }
        Some(())
    }

    unsafe fn check_owner(&self, abi: &mut VectorAbi, actual: u64, expected: u64) -> Option<()> {
        abi.compare(actual, 0);
        if actual != 0 {
            abi.compare(actual, expected);
        }
        self.trap_unless(abi, actual != 0 && actual as u32 == expected as u32)
    }

    unsafe fn enter_registry(
        &self,
        abi: &mut VectorAbi,
        registry: u64,
        guard: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r5 = 0;
        abi.r4 = registry.wrapping_add(LOCK);
        abi.r3 = self.stack + guard;
        self.call(abi, Service::EnterLock, resume)
    }

    pub(super) unsafe fn leave_lock(
        &self,
        abi: &mut VectorAbi,
        guard: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r3 = self.stack + guard;
        self.call(abi, Service::LeaveLock, resume)
    }

    pub(super) unsafe fn destroy_registry(&self, abi: &mut VectorAbi) -> Option<()> {
        let registry = abi.r3;
        abi.r31 = registry;
        abi.r3 = self.get(registry, 8);
        abi.compare(abi.r3, 0);
        if abi.r3 != 0 {
            abi.r11 = self.get(abi.r3, 0);
            abi.r4 = 1;
            abi.r10 = self.get(abi.r11, 0);
            abi.ctr = abi.r10;
            self.call(abi, Service::Indirect, 0x82BF96A0)?;
        }
        abi.r30 = 0;
        abi.r3 = registry.wrapping_add(LOCK);
        self.set(registry, 8, 0);
        self.call(abi, Service::DestroyLock, 0x82BF96B0)?;
        abi.r31 = registry.wrapping_add(LIST);
        abi.r3 = self.get(registry, FIRST);
        abi.compare(abi.r3, 0);
        if abi.r3 != 0 {
            self.call(abi, Service::FreeStorage, 0x82BF96C4)?;
        }
        self.set(registry, FIRST, 0);
        self.set(registry, END, 0);
        self.set(registry, 36, 0);
        Some(())
    }

    pub(super) unsafe fn reset_registry(&self, abi: &mut VectorAbi) -> Option<()> {
        let registry = abi.r3;
        abi.r31 = registry;
        self.enter_registry(abi, registry, 96, 0x82BF970C)?;
        let end = self.get(registry, END);
        let first = self.get(registry, FIRST);
        abi.r11 = end;
        abi.r10 = first;
        abi.r4 = registry.wrapping_add(LIST);
        abi.compare(first, end);
        self.trap_unless(abi, first <= end)?;
        self.set(self.stack, 80, abi.r4);
        abi.compare(first, end);
        self.set(self.stack, 84, end);
        self.trap_unless(abi, first <= end)?;
        abi.r3 = self.stack + 104;
        self.set(self.stack, 92, first);
        self.set(self.stack, 88, abi.r4);
        abi.r6 = self.storage.wide(self.stack as u32, 80);
        abi.r5 = self.storage.wide(self.stack as u32, 88);
        self.call(abi, Service::MoveWordRange, 0x82BF9750)?;
        self.leave_lock(abi, 96, 0x82BF9758)
    }

    unsafe fn write_registry_string(
        &self,
        abi: &mut VectorAbi,
        destination: u64,
        source: u64,
        resume: u32,
    ) -> Option<()> {
        let end = self.script_string_end(abi, source);
        let length = end.wrapping_sub(source).wrapping_sub(1);
        abi.r4 = source;
        abi.r11 = length;
        abi.r3 = destination;
        abi.r5 = u64::from(length as u32);
        self.call(abi, Service::WriteString, resume)
    }

    unsafe fn key_pointer(&self, heap: bool, address: u64) -> u64 {
        if heap {
            address
        } else {
            self.stack + u64::from(KEY_DATA)
        }
    }

    unsafe fn check_key_range(&self, abi: &mut VectorAbi, data: u64, capacity: u64) -> Option<()> {
        let heap = capacity > INLINE_CAPACITY;
        let data_start = self.key_pointer(heap, data);
        let length = abi.r7;
        abi.r9 = data_start;
        if heap {
            abi.compare(data, 0);
        }
        if data_start != 0 {
            abi.r10 = data_start;
            abi.compare(data_start, abi.r9);
            abi.r10 = data_start.wrapping_add(length);
            abi.compare(abi.r9, abi.r10);
        }
        self.trap_unless(abi, data_start != 0 && data_start as u32 <= abi.r10 as u32)?;
        abi.r10 = self.stack + u64::from(KEY);
        self.set(self.stack, 92, abi.r9);
        abi.compare(capacity, 16);
        self.set(self.stack, 88, abi.r10);
        abi.r10 = data_start;
        abi.r5 = data_start.wrapping_add(length);
        abi.condition(abi.r5);
        if abi.r5 as u32 != 0 {
            abi.compare(data_start, abi.r5);
            if data_start as u32 <= abi.r5 as u32 {
                abi.r10 = data_start.wrapping_add(length);
                abi.compare(abi.r5, abi.r10);
            }
        }
        self.trap_unless(abi, abi.r5 as u32 != 0 && abi.cr6 & 2 == 0)?;

        abi.compare(capacity, 16);
        abi.r4 = data_start;
        if heap {
            abi.compare(data, 0);
        }
        if data_start != 0 {
            abi.r10 = data_start;
            abi.compare(data_start, abi.r4);
            abi.r11 = data_start.wrapping_add(length);
            abi.compare(abi.r4, abi.r11);
        }
        self.trap_unless(abi, data_start != 0 && data_start as u32 <= abi.r11 as u32)
    }

    unsafe fn registry_key_matches(
        &self,
        abi: &mut VectorAbi,
        entry: u64,
        key: u64,
        scope: u64,
    ) -> Option<bool> {
        self.set(self.stack, KEY_CAPACITY, INLINE_CAPACITY);
        self.set(self.stack, KEY_LEN, 0);
        self.storage
            .field(self.stack as u32, KEY_DATA)
            .write_volatile(0);
        self.write_registry_string(abi, self.stack + u64::from(KEY), key, 0x82BF9858)?;
        abi.r8 = self.get(self.stack, KEY_CAPACITY);
        abi.r7 = self.get(self.stack, KEY_LEN);
        abi.r11 = self.get(self.stack, KEY_DATA);
        abi.compare(abi.r8, 16);
        self.check_key_range(abi, abi.r11, abi.r8)?;

        abi.r11 = self.stack + u64::from(QUERY);
        abi.r6 = self.storage.wide(self.stack as u32, 88);
        abi.r10 = -2111897600_i64 as u64;
        abi.r8 = abi.r24;
        abi.r7 = abi.r10.wrapping_sub(5656);
        abi.r3 = self.stack + 96;
        self.storage
            .field(self.stack as u32, QUERY)
            .write_volatile(0);
        abi.r9 = 0;
        self.call(abi, Service::PrepareStringRange, 0x82BF9978)?;

        abi.r9 = self.get(self.stack, KEY_CAPACITY);
        abi.r6 = self.get(self.stack, KEY_DATA);
        abi.compare(abi.r9, 16);
        abi.r6 = self.key_pointer(abi.r9 >= 16, abi.r6);
        abi.r4 = 0;
        abi.r7 = self.get(self.stack, KEY_LEN);
        abi.r3 = entry;
        abi.r5 = self.get(entry, 20);
        self.call(abi, Service::CompareString, 0x82BF99A0)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 != 0 {
            return Some(false);
        }
        abi.r11 = self.get(entry, 72);
        abi.compare(abi.r11, scope);
        if abi.r11 as u32 == scope as u32 {
            return Some(true);
        }
        abi.compare(abi.r11, 0);
        Some(abi.r11 == 0)
    }

    unsafe fn release_lookup_key(&self, abi: &mut VectorAbi, matched: bool) -> Option<()> {
        abi.r11 = self.get(self.stack, KEY_CAPACITY);
        abi.compare(abi.r11, 16);
        if abi.r11 >= 16 {
            abi.r3 = self.get(self.stack, KEY_DATA);
            self.call(
                abi,
                Service::FreeStorage,
                if matched { 0x82BF9A30 } else { 0x82BF99D0 },
            )?;
        }
        if !matched {
            self.set(self.stack, KEY_CAPACITY, INLINE_CAPACITY);
            self.set(self.stack, KEY_LEN, 0);
            self.storage
                .field(self.stack as u32, KEY_DATA)
                .write_volatile(0);
        }
        Some(())
    }

    pub(super) unsafe fn find_registry_entry(&self, abi: &mut VectorAbi) -> Option<()> {
        let output = abi.r3;
        let registry = abi.r4;
        let key = abi.r5;
        let entry_kind = abi.r6;
        let scope = abi.r7;
        let list = registry.wrapping_add(LIST);
        abi.r30 = output;
        abi.r11 = self.get(registry, FIRST);
        abi.r10 = self.get(registry, END);
        abi.r28 = 0;
        abi.r29 = key;
        abi.r23 = entry_kind;
        abi.r22 = scope;
        abi.r27 = list;
        self.set(output, 0, 0);
        abi.compare(abi.r11, abi.r10);
        self.trap_unless(abi, abi.r11 <= abi.r10)?;
        let end = self.get(registry, END);
        abi.r25 = end;
        abi.r10 = self.get(registry, FIRST);
        self.set(output, 0, list);
        abi.compare(abi.r10, end);
        self.set(output, 4, abi.r11);
        self.trap_unless(abi, abi.r10 <= end)?;
        abi.r24 = u64::from(self.storage.byte(self.stack as u32, QUERY));
        abi.r26 = INLINE_CAPACITY;

        loop {
            let owner = self.get(output, 0);
            abi.r10 = owner;
            self.check_owner(abi, owner, list)?;
            let cursor = self.get(output, 4);
            abi.r11 = cursor;
            abi.compare(cursor, end);
            if cursor == end {
                break;
            }
            abi.compare(owner, 0);
            self.trap_unless(abi, owner != 0)?;
            abi.r10 = self.get(owner, 8);
            abi.compare(cursor, abi.r10);
            self.trap_unless(abi, cursor < abi.r10)?;
            let entry = self.get(cursor, 0);
            abi.r31 = entry;
            abi.r11 = self.get(entry, 28);
            abi.compare_signed(abi.r11, entry_kind as i32);
            if abi.r11 as u32 == entry_kind as u32 {
                let matched = self.registry_key_matches(abi, entry, key, scope)?;
                self.release_lookup_key(abi, matched)?;
                if matched {
                    break;
                }
            }
            abi.r10 = self.get(output, 0);
            abi.compare(abi.r10, 0);
            self.trap_unless(abi, abi.r10 != 0)?;
            abi.r11 = self.get(output, 4);
            abi.r10 = self.get(abi.r10, 8);
            abi.compare(abi.r11, abi.r10);
            self.trap_unless(abi, abi.r11 < abi.r10)?;
            abi.r11 = abi.r11.wrapping_add(4);
            self.set(output, 4, abi.r11);
        }
        abi.r3 = output;
        Some(())
    }

    pub(super) unsafe fn remove_registry_entry(&self, abi: &mut VectorAbi) -> Option<()> {
        let registry = abi.r3;
        abi.r31 = registry;
        abi.r30 = abi.r4;
        abi.r29 = abi.r5;
        abi.r28 = abi.r6;
        self.enter_registry(abi, registry, GUARD, 0x82BF9A6C)?;
        abi.r7 = abi.r28;
        abi.r6 = abi.r29;
        abi.r5 = abi.r30;
        abi.r4 = registry;
        abi.r3 = self.stack + u64::from(QUERY);
        self.call(abi, Service::FindRegistryEntry, 0x82BF9A84)?;

        let end = self.get(registry, END);
        let first = self.get(registry, FIRST);
        let list = registry.wrapping_add(LIST);
        abi.r11 = end;
        abi.r10 = first;
        abi.r30 = list;
        abi.compare(first, end);
        self.trap_unless(abi, first <= end)?;
        let owner = self.get(self.stack, QUERY);
        abi.r10 = owner;
        self.check_owner(abi, owner, list)?;
        let removed_slot = self.get(self.stack, QUERY + 4);
        abi.r31 = removed_slot;
        abi.compare(removed_slot, end);
        if removed_slot == end {
            self.leave_lock(abi, GUARD, 0x82BF9B3C)?;
            abi.r3 = 0;
            return Some(());
        }
        abi.compare(owner, 0);
        self.trap_unless(abi, owner != 0)?;
        abi.r11 = self.get(owner, 8);
        abi.compare(removed_slot, abi.r11);
        self.trap_unless(abi, removed_slot < abi.r11)?;

        abi.r3 = self.get(removed_slot, 0);
        abi.compare(abi.r3, 0);
        if abi.r3 != 0 {
            abi.r4 = 1;
            self.call(abi, Service::DestroyStringPair, 0x82BF9AF0)?;
        }
        abi.r11 = self.get(registry, END);
        abi.r5 = removed_slot.wrapping_add(4);
        abi.r10 = abi.r11.wrapping_sub(abi.r5);
        abi.r11 = word_count(abi.r10, abi);
        abi.condition(abi.r11);
        if abi.r11 as i32 > 0 {
            abi.r4 = word_bytes(abi.r11);
            abi.r3 = removed_slot;
            abi.r6 = abi.r4;
            self.call(abi, Service::MoveMemory, 0x82BF9B14)?;
        }
        abi.r11 = self.get(registry, END).wrapping_sub(4);
        self.set(registry, END, abi.r11);
        self.leave_lock(abi, GUARD, 0x82BF9B28)?;
        abi.r3 = 1;
        Some(())
    }

    unsafe fn evaluate_trigger(&self, abi: &mut VectorAbi, entry: u64) -> Option<()> {
        abi.r31 = 1;
        abi.r10 = self.get(entry, 52);
        abi.r9 = self.get(entry, 60);
        abi.compare(abi.r10, 0);
        let hits = self.get(entry, 68).wrapping_add(1);
        let policy = abi.r9;
        abi.compare(policy, 3);
        abi.r10 = hits;
        self.set(entry, 68, hits);
        if policy > 3 {
            self.leave_lock(abi, GUARD, 0x82BF9D0C)?;
            return Some(());
        }
        abi.r12 = -2101346304_i64 as u64 - 25508;
        abi.r0 = self.get(abi.r12, word_bytes(policy) as u32);
        abi.ctr = abi.r0;
        let resume = match policy {
            0 => {
                abi.r31 = 0;
                0x82BF9C78
            }
            1 => {
                abi.r11 = self.get(entry, 64);
                abi.r10 = abi.r11.wrapping_sub(hits);
                abi.r9 = u64::from((abi.r10 as u32).leading_zeros());
                abi.r8 = u64::from(abi.r10 as u32 == 0);
                abi.r31 = abi.r8 ^ 1;
                0x82BF9CA0
            }
            2 => {
                let period = self.get(entry, 64);
                abi.r9 = period;
                abi.r11 = u64::from((hits as u32).rotate_left(1));
                let quotient = (hits as i32).checked_div(period as i32).unwrap_or(0);
                abi.r8 = u64::from(quotient as u32);
                abi.r7 = abi.r11.wrapping_sub(1);
                abi.r6 = (i64::from(quotient) * i64::from(period as i32)) as u64;
                abi.r5 = hits.wrapping_sub(abi.r6);
                abi.r4 = period & !abi.r7;
                abi.r3 = u64::from((abi.r5 as u32).leading_zeros());
                if period == 0 {
                    self.call(abi, Service::Trap, 0)?;
                }
                abi.r11 = abi.r3 >> 5 & 1;
                abi.r3 = self.stack + GUARD;
                if abi.r4 as u32 == u32::MAX {
                    self.call(abi, Service::Trap, 0)?;
                }
                abi.r31 = abi.r11 ^ 1;
                0x82BF9CE4
            }
            _ => {
                abi.r11 = self.get(entry, 64);
                abi.compare_signed(hits, abi.r11 as i32);
                abi.r31 = u64::from((hits as i32) < abi.r11 as i32);
                0x82BF9D0C
            }
        };
        self.leave_lock(abi, GUARD, resume)
    }

    pub(super) unsafe fn test_registry_entry(&self, abi: &mut VectorAbi) -> Option<()> {
        let registry = abi.r3;
        let scope = abi.r4;
        let event = abi.r5;
        abi.r31 = event;
        abi.r30 = registry;
        abi.r29 = scope;
        abi.r3 = self.test_registry_event(abi, registry, event, scope)?;
        Some(())
    }

    unsafe fn test_registry_event(
        &self,
        abi: &mut VectorAbi,
        registry: u64,
        event: u64,
        scope: u64,
    ) -> Option<u64> {
        abi.r11 = self.get(event, 0);
        abi.compare_signed(abi.r11, 2);
        if abi.r11 != 2 {
            return Some(1);
        }
        abi.r11 = self.get(event, 20);
        abi.compare_signed(abi.r11, -1);
        if abi.r11 as i32 == -1 {
            return Some(1);
        }
        abi.r11 = self.get(event, 16);
        abi.r10 = u64::from(self.storage.byte(abi.r11 as u32, 0));
        abi.compare(abi.r10, u64::from(b'@'));
        if abi.r10 != u64::from(b'@') {
            return Some(1);
        }
        abi.r11 = self.get(event, 12);
        abi.r10 = u64::from(self.storage.byte(abi.r11 as u32, 0));
        abi.compare(abi.r10, u64::from(b'L'));
        if abi.r10 != u64::from(b'L') {
            return Some(1);
        }
        self.enter_registry(abi, registry, GUARD, 0x82BF9BA8)?;
        abi.r11 = self.get(event, 16);
        abi.r7 = scope;
        abi.r6 = self.get(event, 20);
        abi.r4 = registry;
        abi.r3 = self.stack + u64::from(QUERY);
        abi.r5 = abi.r11.wrapping_add(1);
        self.call(abi, Service::FindRegistryEntry, 0x82BF9BC4)?;

        let end = self.get(registry, END);
        let first = self.get(registry, FIRST);
        let list = registry.wrapping_add(LIST);
        abi.r10 = end;
        abi.r9 = first;
        abi.r11 = list;
        abi.compare(first, end);
        self.trap_unless(abi, first <= end)?;
        let owner = self.get(self.stack, QUERY);
        abi.r9 = owner;
        self.check_owner(abi, owner, list)?;
        let slot = self.get(self.stack, QUERY + 4);
        abi.r11 = slot;
        abi.compare(slot, end);
        if slot == end {
            self.leave_lock(abi, GUARD, 0x82BF9D20)?;
            return Some(1);
        }
        abi.compare(owner, 0);
        self.trap_unless(abi, owner != 0)?;
        abi.r10 = self.get(owner, 8);
        abi.compare(slot, abi.r10);
        self.trap_unless(abi, slot < abi.r10)?;
        let entry = self.get(slot, 0);
        abi.r11 = entry;
        self.evaluate_trigger(abi, entry)?;
        Some(abi.r31)
    }

    pub(super) unsafe fn set_registry_entry(&self, abi: &mut VectorAbi) -> Option<()> {
        let registry = abi.r3;
        let key = abi.r4;
        let kind = abi.r5;
        let scope = abi.r6;
        abi.r30 = key;
        abi.r31 = registry;
        abi.r26 = kind;
        abi.r25 = scope;
        abi.r28 = abi.r7;
        abi.r24 = abi.r8;
        abi.r23 = abi.r9;
        abi.compare(key, 0);
        if key as u32 == 0 {
            abi.r3 = 0;
            return Some(());
        }
        abi.compare_signed(kind, 0);
        if (kind as i32) < 0 {
            abi.r3 = 0;
            return Some(());
        }
        abi.compare(abi.r28, 0);
        if abi.r28 as u32 == 0 {
            abi.r11 = -2113929216_i64 as u64;
            abi.r28 = abi.r11.wrapping_add(3224);
        }
        let label = abi.r28;
        self.enter_registry(abi, registry, GUARD, 0x82BF9FB0)?;
        abi.r7 = scope;
        abi.r6 = kind;
        abi.r5 = key;
        abi.r4 = registry;
        abi.r3 = self.stack + u64::from(QUERY);
        self.call(abi, Service::FindRegistryEntry, 0x82BF9FC8)?;

        let end = self.get(registry, END);
        let first = self.get(registry, FIRST);
        let list = registry.wrapping_add(LIST);
        abi.r11 = end;
        abi.r10 = first;
        abi.r27 = list;
        abi.compare(first, end);
        self.trap_unless(abi, first <= end)?;
        let owner = self.get(self.stack, QUERY);
        abi.r9 = owner;
        self.check_owner(abi, owner, list)?;
        let slot = self.get(self.stack, QUERY + 4);
        abi.r10 = slot;
        abi.r29 = 0;
        abi.compare(slot, end);
        let entry = if slot == end {
            abi.r3 = 76;
            self.call(abi, Service::AllocateStorage, 0x82BFA034)?;
            let allocated = abi.r3;
            abi.compare(allocated, 0);
            if allocated as u32 == 0 {
                self.leave_lock(abi, GUARD, 0x82BFA074)?;
                abi.r3 = 0;
                return Some(());
            }
            self.set(allocated, 20, 0);
            abi.r31 = allocated;
            self.set(allocated, 24, INLINE_CAPACITY);
            self.storage.field(allocated as u32, 4).write_volatile(0);
            self.set(allocated, 56, INLINE_CAPACITY);
            abi.r11 = allocated.wrapping_add(32);
            self.set(allocated, 52, 0);
            self.storage.field(allocated as u32, 36).write_volatile(0);
            allocated
        } else {
            abi.compare(owner, 0);
            self.trap_unless(abi, owner != 0)?;
            abi.r11 = self.get(owner, 8);
            abi.compare(slot, abi.r11);
            self.trap_unless(abi, slot < abi.r11)?;
            self.get(slot, 0)
        };
        abi.r31 = entry;
        self.set(self.stack, QUERY, entry);
        abi.compare(entry, 0);
        if entry as u32 == 0 {
            self.leave_lock(abi, GUARD, 0x82BFA074)?;
            abi.r3 = 0;
            return Some(());
        }
        self.write_registry_string(abi, entry, key, 0x82BFA0AC)?;
        self.set(entry, 28, kind);
        self.write_registry_string(abi, entry.wrapping_add(32), label, 0x82BFA0DC)?;
        self.set(entry, 60, abi.r24);
        self.set(entry, 64, abi.r23);
        abi.r4 = self.stack + u64::from(QUERY);
        self.set(entry, 72, scope);
        abi.r3 = list;
        self.set(entry, 68, 0);
        self.call(abi, Service::AppendWord, 0x82BFA0F8)?;
        self.leave_lock(abi, GUARD, 0x82BFA100)?;
        abi.r3 = 1;
        Some(())
    }
}
