//! Big-endian PowerPC register spill and restore operations.

#[inline]
unsafe fn save_registers(registers: *const u64, stack: *mut u64, count: usize) {
    for index in 0..count {
        let value = registers.add(index).read();
        stack.add(index).write_volatile(value.to_be());
    }
}

#[inline]
unsafe fn restore_registers(stack: *const u64, registers: *mut u64, count: usize) {
    for index in 0..count {
        let value = stack.add(index).read_volatile();
        registers.add(index).write(u64::from_be(value));
    }
}

// The adapter checks that the stack span is aligned and lies in one guest page.
// Register slots are contiguous 64-bit words in the native PPC context. The
// GPR spill format ends with one 32-bit link word.
#[no_mangle]
pub unsafe extern "C" fn fable2_guest_save_gpr(
    registers: *const u64,
    stack: *mut u64,
    count: usize,
    link: u32,
) {
    save_registers(registers, stack, count);
    stack.add(count).cast::<u32>().write_volatile(link.to_be());
}

#[no_mangle]
pub unsafe extern "C" fn fable2_guest_restore_gpr(
    stack: *const u64,
    registers: *mut u64,
    count: usize,
) -> u32 {
    restore_registers(stack, registers, count);
    u32::from_be(stack.add(count).cast::<u32>().read_volatile())
}

#[no_mangle]
pub unsafe extern "C" fn fable2_guest_save_fpr(
    registers: *const u64,
    stack: *mut u64,
    count: usize,
) {
    save_registers(registers, stack, count);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_guest_restore_fpr(
    stack: *const u64,
    registers: *mut u64,
    count: usize,
) {
    restore_registers(stack, registers, count);
}
