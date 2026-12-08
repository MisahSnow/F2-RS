//! Keyboard prompt labels for the port's controller icon overlays.

use crate::input::{mouse_alias, prompt_target, trim_name};
use std::collections::BTreeMap;
use std::ffi::c_void;

fn known_key(key: &str) -> bool {
    if matches!(key.as_bytes(), [b'A'..=b'Z' | b'0'..=b'9']) {
        return true;
    }
    if let Some(function) = key.strip_prefix('F') {
        if function
            .as_bytes()
            .first()
            .is_some_and(|c| matches!(c, b'1'..=b'9'))
            && function.parse::<u8>().is_ok_and(|n| (1..=24).contains(&n))
            && function.len() <= 2
        {
            return true;
        }
    }
    if let Some(numpad) = key.strip_prefix("Numpad") {
        return (numpad.len() == 1 && numpad.as_bytes()[0].is_ascii_digit())
            || matches!(numpad, "Enter" | "Plus" | "Minus" | "Star" | "Slash");
    }
    matches!(
        key,
        "Backtick"
            | "Minus"
            | "Plus"
            | "Comma"
            | "Period"
            | "Semicolon"
            | "Slash"
            | "Backslash"
            | "LBracket"
            | "RBracket"
            | "Quote"
            | "Escape"
            | "Return"
            | "Space"
            | "Tab"
            | "Backspace"
            | "Delete"
            | "Insert"
            | "Home"
            | "End"
            | "PageUp"
            | "PageDown"
            | "Left"
            | "Right"
            | "Up"
            | "Down"
            | "Shift"
            | "Control"
            | "Alt"
            | "PrintScreen"
            | "Pause"
            | "CapsLock"
            | "NumLock"
            | "ScrollLock"
            | "LMB"
            | "RMB"
            | "MMB"
            | "XMB1"
            | "XMB2"
    )
}

fn short_name(key: &str) -> &str {
    match key {
        "Escape" => "Esc",
        "Return" => "Enter",
        "Backspace" => "Bksp",
        "Control" => "Ctrl",
        "PageUp" => "PgUp",
        "PageDown" => "PgDn",
        "PrintScreen" => "PrtSc",
        "CapsLock" => "Caps",
        "NumLock" => "NumLk",
        "ScrollLock" => "ScrLk",
        "Up" => "↑",
        "Down" => "↓",
        "Left" => "←",
        "Right" => "→",
        _ => key,
    }
}

fn resolve_labels<'a>(map: &'a [u8], reserved: &[u8]) -> BTreeMap<&'static str, (u8, &'a str)> {
    let mut labels = BTreeMap::new();
    for item in map.split(|&byte| byte == b',') {
        let Some(colon) = item.iter().position(|&byte| byte == b':') else {
            continue;
        };
        let key = trim_name(&item[..colon]);
        let Some(target) = prompt_target(&item[colon + 1..]) else {
            continue;
        };
        let mouse = mouse_alias(key);
        let key = match mouse {
            1 => "LMB",
            2 => "RMB",
            4 => "MMB",
            5 => "XMB1",
            6 => "XMB2",
            _ => match std::str::from_utf8(key) {
                Ok(key) => key,
                Err(_) => continue,
            },
        };
        if key.as_bytes() == reserved || !known_key(key) {
            continue;
        }
        let priority = if mouse != 0 || matches!(key, "Shift" | "Control" | "Alt") {
            1
        } else {
            2
        };
        let entry = labels.entry(target).or_insert((0, ""));
        if priority > entry.0 {
            *entry = (priority, short_name(key));
        }
    }
    labels
}

fn icon_label<'a>(
    path: &str,
    mouse_look: bool,
    label: impl Fn(&str) -> Option<&'a str>,
) -> Option<String> {
    let path = path.to_ascii_lowercase();
    let leaf = path
        .strip_prefix("art\\gui\\controller\\")?
        .strip_suffix(".tex")?
        .rsplit('\\')
        .next()?;
    let leaf = leaf.strip_prefix("anim").unwrap_or(leaf);
    let target = match leaf {
        "icon_button_a" => "a",
        "icon_button_b" => "b",
        "icon_button_x" => "x",
        "icon_button_y" => "y",
        "leftbutton" => "lb",
        "rightbutton" => "rb",
        "lefttrigger" | "icon_button_lt" => "lt",
        "righttrigger" => "rt",
        "start" => "pause",
        "back" => "select",
        "leftup" => "stickup",
        "leftdown" => "stickdown",
        "leftleft" => "stickleft",
        "leftright" => "stickright",
        "left" => {
            return Some(format!(
                "{} {}\n{} {}",
                label("stickup")?,
                label("stickleft")?,
                label("stickdown")?,
                label("stickright")?
            ))
        }
        "dpad" => {
            return Some(format!(
                "{} {}\n{} {}",
                label("up")?,
                label("left")?,
                label("down")?,
                label("right")?
            ))
        }
        "right" | "rightup" | "rightdown" | "rightleft" | "rightright" => {
            return mouse_look.then(|| "Mouse".into())
        }
        _ => return None,
    };
    label(target).map(str::to_owned)
}

type Label = unsafe extern "C" fn(*mut c_void, *const u8, usize, *const u8, usize) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prompt_labels(
    map: *const u8,
    map_len: usize,
    reserved: *const u8,
    reserved_len: usize,
    state: *mut c_void,
    emit: Label,
) -> bool {
    if map_len == 0 {
        return true;
    }
    let map = std::slice::from_raw_parts(map, map_len);
    let reserved = if reserved_len == 0 {
        &[]
    } else {
        std::slice::from_raw_parts(reserved, reserved_len)
    };
    resolve_labels(map, reserved)
        .into_iter()
        .all(|(name, (_, label))| {
            emit(
                state,
                name.as_ptr(),
                name.len(),
                label.as_ptr(),
                label.len(),
            )
        })
}

#[repr(C)]
pub struct BorrowedLabel {
    data: *const u8,
    length: usize,
}

type Lookup = unsafe extern "C" fn(*mut c_void, *const u8, usize) -> BorrowedLabel;
type EmitIcon = unsafe extern "C" fn(*mut c_void, *const u8, usize) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_icon_label(
    name: *const u8,
    length: usize,
    mouse_look: bool,
    state: *mut c_void,
    lookup: Lookup,
    emit: EmitIcon,
) -> bool {
    if length == 0 {
        return false;
    }
    let Ok(name) = std::str::from_utf8(std::slice::from_raw_parts(name, length)) else {
        return false;
    };
    let label = icon_label(name, mouse_look, |name| {
        let view = lookup(state, name.as_ptr(), name.len());
        if view.data.is_null() {
            return None;
        }
        std::str::from_utf8(std::slice::from_raw_parts(view.data, view.length)).ok()
    });
    match label {
        Some(value) => emit(state, value.as_ptr(), value.len()),
        None => false,
    }
}
