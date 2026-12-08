//! Text widget command arguments and renderer resource ownership.

use crate::ui_records::{fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage};

const TEXT_STATE: u32 = 0x8333_0000;
const RENDERER: u32 = 18_952;
const RENDERER_PHASE: u32 = 18_956;
const RENDERING_ENABLED: u32 = 18_960;
const EMPTY_TEXT: u64 = (-2113339392_i64 + 63) as u64;
const DEFAULT_POSITION: u32 = 0x8200_0c0c;

#[repr(C)]
pub struct TextDispatch {
    handle: u32,
    object: u32,
    table: u32,
    method: u32,
    first_word: u32,
    second_word: u32,
    text: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_dispatch(
    base: *mut u8,
    command: u32,
    slot: u32,
    arguments: u8,
) -> TextDispatch {
    let memory = RecordStorage(base);
    let handle = memory.word(command, 4);
    let object = memory.word(handle, 0);
    let mut dispatch = TextDispatch {
        handle,
        object,
        table: 0,
        method: 0,
        first_word: 0,
        second_word: 0,
        text: 0,
    };
    if object != 0 {
        dispatch.table = memory.word(object, 0);
        dispatch.method = memory.word(dispatch.table, slot);
        if arguments != 0 {
            dispatch.first_word = memory.word(command, 8);
        }
        if arguments == 2 {
            dispatch.second_word = memory.word(command, 12);
        }
        if arguments == 3 {
            dispatch.text = if dispatch.first_word == 0 {
                EMPTY_TEXT
            } else {
                u64::from(memory.word(dispatch.first_word, 0))
            };
        }
    }
    dispatch
}

#[repr(C)]
pub struct RendererCommand {
    renderer: u32,
    first: u32,
    second: u32,
    third: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_renderer_command(
    base: *mut u8,
    record: u32,
    words: u8,
    guarded: bool,
) -> RendererCommand {
    let memory = RecordStorage(base);
    let renderer = memory.word(TEXT_STATE, RENDERER);
    let mut command = RendererCommand {
        renderer,
        first: 0,
        second: 0,
        third: 0,
    };
    if !guarded || renderer != 0 {
        if words >= 1 {
            command.first = memory.word(record, 4);
        }
        if words >= 2 {
            command.second = memory.word(record, 8);
        }
        if words >= 3 {
            command.third = memory.word(record, 12);
        }
    }
    command
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_rendering_enabled(base: *mut u8) -> u8 {
    RecordStorage(base).byte(TEXT_STATE, RENDERING_ENABLED)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_renderer_phase(base: *mut u8) -> u32 {
    RecordStorage(base).word(TEXT_STATE, RENDERER_PHASE)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_set_renderer_phase(base: *mut u8, phase: u32) {
    RecordStorage(base).store(TEXT_STATE, RENDERER_PHASE, phase);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_record_argument(
    base: *mut u8,
    record: u32,
    offset: u32,
) -> u32 {
    RecordStorage(base).word(record, offset)
}

#[repr(u32)]
pub enum QueuedTextStage {
    SelectRenderer,
    Update,
    Clear,
    Register,
    Notify,
    SelectCompletion,
    ConstructReference,
    ResolveReference,
    ReleaseReference,
    CheckEnabled,
    DispatchReference,
    Unavailable,
}

type QueuedTextCallback =
    unsafe extern "C" fn(*mut std::ffi::c_void, QueuedTextStage, u64, u64, u64, *mut u64) -> bool;

struct QueuedTextCall {
    memory: RecordStorage,
    context: *mut std::ffi::c_void,
    callback: QueuedTextCallback,
}

impl QueuedTextCall {
    unsafe fn call(&self, stage: QueuedTextStage, a: u64, b: u64, c: u64) -> Option<u64> {
        let mut result = 0;
        (self.callback)(self.context, stage, a, b, c, &mut result).then_some(result)
    }

    unsafe fn submit(&self, record: u64, clear: bool) -> Option<()> {
        use QueuedTextStage::*;
        let command = fable2_ui_text_renderer_command(
            self.memory.0,
            record as u32,
            if clear { 1 } else { 2 },
            true,
        );
        self.call(SelectRenderer, u64::from(command.renderer), 0, 0)?;
        if command.renderer != 0 {
            let (stage, completion) = if clear { (Clear, 8) } else { (Update, 12) };
            let record = self.call(
                stage,
                u64::from(command.first),
                u64::from(command.second),
                0,
            )?;
            let event = self.memory.word(record as u32, completion);
            self.call(Notify, u64::from(event), 0, 0)?;
        }
        Some(())
    }

    unsafe fn register(&self, record: u64) -> Option<()> {
        use QueuedTextStage::*;
        let key = u64::from(self.memory.word(record as u32, 4));
        let kind = u64::from(self.memory.word(record as u32, 8));
        let record = self.call(Register, key, record.wrapping_add(12), kind)?;
        let event = u64::from(self.memory.word(record as u32, 16));
        self.call(SelectCompletion, event, 0, 0)?;
        if event != 0 {
            self.call(Notify, event, 0, 0)?;
        }
        Some(())
    }

    unsafe fn dispatch_reference(&self, name: u64, temporary: u64) -> Option<()> {
        use QueuedTextStage::*;
        self.call(ConstructReference, temporary, name, 0)?;
        let value = self.call(ResolveReference, temporary, 0, 0)?;
        let value = self.call(ReleaseReference, temporary, value, 0)?;
        let enabled = u64::from(self.memory.byte(TEXT_STATE, RENDERING_ENABLED));
        self.call(CheckEnabled, enabled, 0, 0)?;
        if enabled != 0 {
            let renderer = self.memory.word(TEXT_STATE, RENDERER);
            self.call(SelectRenderer, u64::from(renderer), 0, 0)?;
            if renderer != 0 {
                self.call(DispatchReference, value, 0, 0)?;
                return Some(());
            }
        }
        self.call(Unavailable, 0, 0, 0)?;
        Some(())
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_dispatch_queued_text(
    base: *mut u8,
    record: u64,
    clear: bool,
    context: *mut std::ffi::c_void,
    callback: QueuedTextCallback,
) {
    QueuedTextCall {
        memory: RecordStorage(base),
        context,
        callback,
    }
    .submit(record, clear);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_queued_text(
    base: *mut u8,
    record: u64,
    context: *mut std::ffi::c_void,
    callback: QueuedTextCallback,
) {
    QueuedTextCall {
        memory: RecordStorage(base),
        context,
        callback,
    }
    .register(record);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_dispatch_text_reference(
    base: *mut u8,
    name: u64,
    temporary: u64,
    context: *mut std::ffi::c_void,
    callback: QueuedTextCallback,
) {
    QueuedTextCall {
        memory: RecordStorage(base),
        context,
        callback,
    }
    .dispatch_reference(name, temporary);
}

#[no_mangle]
pub unsafe extern "C-unwind" fn fable2_ui_submit_text_frame(
    context: *mut std::ffi::c_void,
    submit: unsafe extern "C-unwind" fn(*mut std::ffi::c_void),
) {
    submit(context);
}

#[no_mangle]
pub extern "C" fn fable2_ui_empty_text_command() {}

#[no_mangle]
pub extern "C" fn fable2_ui_text_command_size() -> u64 {
    80
}

type VectorBytes = [u8; 16];

// The guest ABI requires the four intermediate vector registers as well as
// the position passed to the renderer. Keep their byte order independent of
// host SIMD support.
unsafe fn load_left(memory: RecordStorage, address: u32) -> VectorBytes {
    let mut result = [0; 16];
    let padding = (address & 15) as usize;
    let block = address & !15;
    for (index, byte) in result[padding..].iter_mut().enumerate() {
        *byte = memory.byte(block, 15 - index as u32);
    }
    result
}

#[repr(C)]
struct LayoutAxis {
    value: VectorBytes,
    first: VectorBytes,
    second: VectorBytes,
    third: VectorBytes,
}

#[repr(C)]
pub struct TextLayoutCommand {
    axes: [LayoutAxis; 3],
    defaults: [VectorBytes; 3],
    default: f64,
    scale: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_unpack_text_layout(
    base: *mut u8,
    record: u32,
    spill: u32,
) -> TextLayoutCommand {
    let memory = RecordStorage(base);
    let scale = fable2_ui_expand_float(memory.word(record, 40));
    let default = fable2_ui_expand_float(memory.word(DEFAULT_POSITION, 0));
    let bits = fable2_ui_float_bits(default);

    memory.store(spill, 0, bits);
    let first_default = load_left(memory, spill);
    memory.store(spill, 0, bits);
    let second_default = load_left(memory, spill);
    let offsets = [4_u32, 16, 28];
    let firsts = offsets.map(|offset| load_left(memory, record.wrapping_add(offset)));
    let seconds = offsets.map(|offset| load_left(memory, record.wrapping_add(offset + 4)));
    let thirds = offsets.map(|offset| load_left(memory, record.wrapping_add(offset + 8)));
    memory.store(spill, 4, bits);
    let defaults = [
        first_default,
        second_default,
        load_left(memory, spill.wrapping_add(4)),
    ];

    let axes = std::array::from_fn(|index| {
        let mut first = firsts[index];
        let second = seconds[index];
        let mut third = thirds[index];
        first[8..12].copy_from_slice(&second[12..16]);
        third[8..12].copy_from_slice(&defaults[index][12..16]);
        let mut value = first;
        value[..8].copy_from_slice(&third[8..16]);
        LayoutAxis {
            value,
            first,
            second,
            third,
        }
    });
    TextLayoutCommand {
        axes,
        defaults,
        default,
        scale,
    }
}

#[repr(C)]
pub struct TextPosition {
    value: VectorBytes,
    first: VectorBytes,
    second: VectorBytes,
    third: VectorBytes,
    fourth: VectorBytes,
    default: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_position(
    base: *mut u8,
    position: u32,
    spill: u32,
) -> TextPosition {
    let memory = RecordStorage(base);
    let mut first = load_left(memory, position);
    let second = load_left(memory, position.wrapping_add(4));
    first[8..12].copy_from_slice(&second[12..16]);
    let default = fable2_ui_expand_float(memory.word(DEFAULT_POSITION, 0));
    let mut third = load_left(memory, position.wrapping_add(8));
    memory.store(spill, 0, fable2_ui_float_bits(default));
    let fourth = load_left(memory, spill);
    third[8..12].copy_from_slice(&fourth[12..16]);
    let mut value = first;
    value[..8].copy_from_slice(&third[8..16]);
    TextPosition {
        value,
        first,
        second,
        third,
        fourth,
        default,
    }
}

#[repr(C)]
pub struct TextBox {
    address: u32,
    table: u32,
    destroy: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_box_release(base: *mut u8, temporary: u32) -> TextBox {
    let memory = RecordStorage(base);
    let address = memory.word(temporary, 4);
    let table = if address == 0 {
        0
    } else {
        memory.word(address, 0)
    };
    let destroy = if address == 0 {
        0
    } else {
        memory.word(table, 4)
    };
    TextBox {
        address,
        table,
        destroy,
    }
}

#[repr(C)]
pub struct ResourceLink {
    handle: u32,
    object: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resource_link(
    base: *mut u8,
    record: u32,
    handle_field: u32,
    temporary: u32,
    slot: u32,
    mark_missing: bool,
) -> ResourceLink {
    let memory = RecordStorage(base);
    let handle = memory.word(record, handle_field);
    memory.store(temporary, 4, 0);
    memory.store(temporary, 0, 0);
    let object = memory.word(handle, 0);
    if object != 0 {
        memory.store(object, slot, handle);
    }
    if mark_missing {
        let handle = if object == 0 {
            handle
        } else {
            memory.word(record, handle_field)
        };
        memory
            .field(handle, 17)
            .write_volatile(u8::from(object == 0));
    }
    ResourceLink { handle, object }
}
