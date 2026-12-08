#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Binding {
    key: u16,
    button: u16,
    trigger: u8,
    axis: i8,
    sign: i8,
}

pub(super) fn trim_name(mut name: &[u8]) -> &[u8] {
    while matches!(name.first(), Some(b' ' | b'\t')) {
        name = &name[1..];
    }
    while matches!(name.last(), Some(b' ' | b'\t')) {
        name = &name[..name.len() - 1];
    }
    name
}

fn upper_name<const N: usize>(name: &[u8], output: &mut [u8; N]) -> usize {
    let name = trim_name(name);
    if name.len() > output.len() {
        return 0;
    }
    for (byte, &input) in output.iter_mut().zip(name) {
        *byte = input.to_ascii_uppercase();
    }
    name.len()
}

fn controller_target(name: &[u8]) -> Binding {
    let mut target = Binding::default();
    let mut upper = [0; 10];
    let len = upper_name(name, &mut upper);
    target.button = match &upper[..len] {
        b"A" => 0x1000,
        b"B" => 0x2000,
        b"X" => 0x4000,
        b"Y" => 0x8000,
        b"LB" | b"LSHOULDER" => 0x0100,
        b"RB" | b"RSHOULDER" => 0x0200,
        b"UP" | b"DUP" => 0x0001,
        b"DOWN" | b"DDOWN" => 0x0002,
        b"LEFT" | b"DLEFT" => 0x0004,
        b"RIGHT" | b"DRIGHT" => 0x0008,
        b"START" | b"PAUSE" => 0x0010,
        b"BACK" | b"VIEW" | b"SELECT" => 0x0020,
        b"L3" | b"LTHUMB" => 0x0040,
        b"R3" | b"RTHUMB" => 0x0080,
        b"LT" | b"LTRIGGER" => {
            target.trigger = b'L';
            0
        }
        b"RT" | b"RTRIGGER" => {
            target.trigger = b'R';
            0
        }
        b"STICKUP" | b"LU" => {
            target.axis = 2;
            target.sign = 1;
            0
        }
        b"STICKDOWN" | b"LD" => {
            target.axis = 2;
            target.sign = -1;
            0
        }
        b"STICKLEFT" | b"LL" => {
            target.axis = 1;
            target.sign = -1;
            0
        }
        b"STICKRIGHT" | b"LR" => {
            target.axis = 1;
            target.sign = 1;
            0
        }
        _ => 0,
    };
    target
}

pub(super) fn mouse_alias(name: &[u8]) -> u16 {
    let mut upper = [0; 11];
    let len = upper_name(name, &mut upper);
    match &upper[..len] {
        b"LMB" | b"LEFTMOUSE" => 1,
        b"RMB" | b"RIGHTMOUSE" => 2,
        b"MMB" | b"MIDDLEMOUSE" => 4,
        b"XMB1" | b"XBUTTON1" | b"SIDEBUTTON1" => 5,
        b"XMB2" | b"XBUTTON2" | b"SIDEBUTTON2" => 6,
        _ => 0,
    }
}

pub(super) fn prompt_target(name: &[u8]) -> Option<&'static str> {
    let target = controller_target(name);
    Some(
        match (target.button, target.trigger, target.axis, target.sign) {
            (0x1000, _, _, _) => "a",
            (0x2000, _, _, _) => "b",
            (0x4000, _, _, _) => "x",
            (0x8000, _, _, _) => "y",
            (0x0100, _, _, _) => "lb",
            (0x0200, _, _, _) => "rb",
            (0x0001, _, _, _) => "up",
            (0x0002, _, _, _) => "down",
            (0x0004, _, _, _) => "left",
            (0x0008, _, _, _) => "right",
            (0x0010, _, _, _) => "pause",
            (0x0020, _, _, _) => "select",
            (0x0040, _, _, _) => "l3",
            (0x0080, _, _, _) => "r3",
            (_, b'L', _, _) => "lt",
            (_, b'R', _, _) => "rt",
            (_, _, 2, 1) => "stickup",
            (_, _, 2, -1) => "stickdown",
            (_, _, 1, -1) => "stickleft",
            (_, _, 1, 1) => "stickright",
            _ => return None,
        },
    )
}

type ResolveKey = unsafe extern "C" fn(*mut std::ffi::c_void, *const u8, usize) -> u16;

// The caller provides len readable bytes and capacity writable Binding slots.
// ResolveKey is the host SDK's virtual-key lookup and cannot unwind.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_parse_bindings(
    text: *const u8,
    len: usize,
    output: *mut Binding,
    capacity: usize,
    context: *mut std::ffi::c_void,
    resolve_key: ResolveKey,
) -> usize {
    if len == 0 || capacity == 0 {
        return 0;
    }
    let text = std::slice::from_raw_parts(text, len);
    let mut written = 0;
    for entry in text.split(|&byte| byte == b',') {
        let mut names = entry.splitn(2, |&byte| byte == b':');
        let Some((name, target)) = names.next().zip(names.next()) else {
            continue;
        };
        let mut binding = controller_target(target);
        if binding.button == 0 && binding.trigger == 0 && binding.axis == 0 {
            continue;
        }
        let name = trim_name(name);
        binding.key = resolve_key(context, name.as_ptr(), name.len());
        if binding.key == 0 {
            binding.key = mouse_alias(name);
        }
        if binding.key != 0 {
            output.add(written).write(binding);
            written += 1;
            if written == capacity {
                break;
            }
        }
    }
    written
}

const STICK_MAX: i64 = 32767;

#[repr(C)]
pub struct StickDelta {
    x: i32,
    y: i32,
    clipped: bool,
}

#[no_mangle]
pub extern "C" fn fable2_host_mouse_to_stick(dx: i32, dy: i32, scale: i32) -> StickDelta {
    let x = i64::from(dx) * i64::from(scale);
    let y = -i64::from(dy) * i64::from(scale);
    let rx = x.clamp(-STICK_MAX, STICK_MAX);
    let ry = y.clamp(-STICK_MAX, STICK_MAX);
    StickDelta {
        x: rx as i32,
        y: ry as i32,
        clipped: x != rx || y != ry,
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
struct Movement {
    start: i64,
    end: i64,
    dx: i32,
    dy: i32,
}

const CAPACITY: usize = 256;

#[repr(C)]
pub struct VelocityWindow {
    events: [Movement; CAPACITY],
    head: usize,
    count: usize,
}

impl VelocityWindow {
    fn pop(&mut self) {
        self.head = (self.head + 1) % CAPACITY;
        self.count -= 1;
    }
}

#[no_mangle]
pub extern "C" fn fable2_host_velocity_add(
    state: &mut VelocityWindow,
    start: i64,
    end: i64,
    dx: i32,
    dy: i32,
) {
    if dx == 0 && dy == 0 {
        return;
    }
    if state.count == CAPACITY {
        state.pop();
    }
    let start = start.clamp(end.saturating_sub(50_000), end);
    state.events[(state.head + state.count) % CAPACITY] = Movement { start, end, dx, dy };
    state.count += 1;
}

#[repr(C)]
pub struct Delta {
    x: f64,
    y: f64,
}

#[no_mangle]
pub extern "C" fn fable2_host_velocity_sum(
    state: &mut VelocityWindow,
    now: i64,
    window: i64,
) -> Delta {
    let oldest = now.saturating_sub(window);
    while state.count > 0 && state.events[state.head].end <= oldest {
        state.pop();
    }
    let mut sum = Delta { x: 0.0, y: 0.0 };
    for i in 0..state.count {
        let event = state.events[(state.head + i) % CAPACITY];
        let fraction = if event.end > event.start {
            let a = event.start.max(oldest);
            let b = event.end.min(now);
            if b > a {
                (b - a) as f64 / (event.end - event.start) as f64
            } else {
                0.0
            }
        } else if event.end > oldest && event.end <= now {
            1.0
        } else {
            0.0
        };
        sum.x += f64::from(event.dx) * fraction;
        sum.y += f64::from(event.dy) * fraction;
    }
    sum
}

#[no_mangle]
pub extern "C" fn fable2_host_velocity_to_stick(x: f64, y: f64, seconds: f64, scale: i32) -> Delta {
    let gain = if seconds > 0.0 {
        f64::from(scale) * ((1.0 / 30.0) / seconds) / STICK_MAX as f64
    } else {
        0.0
    };
    Delta {
        x: x * gain,
        y: -y * gain,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn controller_spellings_and_mouse_fallbacks() {
        assert_eq!(controller_target(b"   sTiCkrIGHt\t").axis, 1);
        assert_eq!(controller_target(b"lsHOULDER").button, 0x100);
        assert_eq!(controller_target(b" SELECT ").button, 0x20);
        assert_eq!(controller_target(b" RT ").trigger, b'R');
        assert_eq!(controller_target(b"A\n").button, 0);
        assert_eq!(mouse_alias(b" sidebutton2"), 6);
        assert_eq!(mouse_alias(b"MiddleMouse "), 4);
    }
}

const BUTTON_NAMES: &[(u16, &[u8])] = &[
    (0x0400, b"Guide"),
    (0x1000, b"A"),
    (0x2000, b"B"),
    (0x4000, b"X"),
    (0x8000, b"Y"),
    (0x0100, b"LB"),
    (0x0200, b"RB"),
    (0x0010, b"Start"),
    (0x0020, b"Back"),
    (0x0040, b"L3"),
    (0x0080, b"R3"),
    (0x0001, b"Up"),
    (0x0002, b"Down"),
    (0x0004, b"Left"),
    (0x0008, b"Right"),
];

fn combo_mask(text: &[u8]) -> Option<u16> {
    let mut mask = 0;
    for token in text.split(|byte| matches!(byte, b'+' | b',')) {
        let token = trim_name(token);
        let mut upper = [0; 6];
        let len = upper_name(token, &mut upper);
        if !token.is_empty() && len == 0 {
            return None;
        }
        let name: &[u8] = match &upper[..len] {
            b"" | b"OFF" | b"NONE" | b"FALSE" => continue,
            b"TRUE" | b"HOME" | b"XBOX" => b"GUIDE",
            b"LS" | b"LTHUMB" => b"L3",
            b"RS" | b"RTHUMB" => b"R3",
            b"SELECT" => b"BACK",
            _ => token,
        };
        mask |= BUTTON_NAMES
            .iter()
            .find(|(_, spelling)| spelling.eq_ignore_ascii_case(name))?
            .0;
    }
    Some(mask)
}

// Positive masks fit in 16 bits. -1 reports an invalid token and lets the
// caller keep its prior mapping. Names are byte strings in the user's config.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_pad_combo(text: *const u8, len: usize) -> i32 {
    if len == 0 {
        return 0;
    }
    let text = std::slice::from_raw_parts(text, len);
    combo_mask(text).map_or(-1, i32::from)
}

fn format_combo(mask: u16, output: &mut [u8]) -> usize {
    if mask == 0 {
        if output.len() < 3 {
            return 0;
        }
        output[..3].copy_from_slice(b"Off");
        return 3;
    }
    let mut used = 0;
    for &(bit, name) in BUTTON_NAMES {
        if mask & bit == 0 {
            continue;
        }
        let separator = if used > 0 { b" + ".as_slice() } else { b"" };
        if output.len() - used < separator.len() + name.len() {
            return 0;
        }
        output[used..used + separator.len()].copy_from_slice(separator);
        used += separator.len();
        output[used..used + name.len()].copy_from_slice(name);
        used += name.len();
    }
    used
}

#[no_mangle]
pub unsafe extern "C" fn fable2_host_pad_combo_name(
    mask: u16,
    output: *mut u8,
    len: usize,
) -> usize {
    if len == 0 {
        return 0;
    }
    format_combo(mask, std::slice::from_raw_parts_mut(output, len))
}

#[cfg(test)]
mod combos {
    use super::*;

    #[test]
    fn combo_aliases_and_round_trip() {
        assert_eq!(
            combo_mask(b" Off + true , lthumb + rThumb + Select "),
            Some(0x4e0)
        );
        assert_eq!(combo_mask(b"LB+Pause"), None);
        let mut output = [0u8; 128];
        for mask in 0..=u16::MAX {
            let len = format_combo(mask, &mut output);
            assert_eq!(combo_mask(&output[..len]), Some(mask & 0xf7ff));
        }
    }
}
