//! Route the focused Fable window when Niri controls its placement.

use std::ffi::{c_char, CStr};
use std::process::Command;

fn focused_id(reply: &str, app_id: &str, title: &str) -> Option<u64> {
    let mut lines = reply.lines();
    let (id, state) = lines.next()?.strip_prefix("Window ID ")?.split_once(':')?;
    if state.trim() != "(focused)" {
        return None;
    }
    let property = |name: &str| {
        reply.lines().find_map(|line| {
            line.trim_start()
                .strip_prefix(name)?
                .trim()
                .strip_prefix('"')?
                .strip_suffix('"')
        })
    };
    if property("App ID:")? == app_id && property("Title:")? == title {
        id.parse().ok()
    } else {
        None
    }
}

fn move_focused_window(app_id: &str, title: &str, output: &str) -> bool {
    if std::env::var_os("NIRI_SOCKET").is_none()
        || app_id.is_empty()
        || output.is_empty()
        || !output
            .bytes()
            .all(|c| c.is_ascii_alphanumeric() || c == b'-')
    {
        return false;
    }
    let Ok(query) = Command::new("niri")
        .args(["msg", "focused-window"])
        .output()
    else {
        return false;
    };
    let Some(id) = focused_id(&String::from_utf8_lossy(&query.stdout), app_id, title) else {
        return false;
    };
    // Use the verified ID so a focus change cannot move another application.
    Command::new("niri")
        .args([
            "msg",
            "action",
            "move-window-to-monitor",
            "--id",
            &id.to_string(),
            output,
        ])
        .output()
        .is_ok_and(|result| result.status.success())
}

/// The SDL adapter supplies valid, NUL-terminated UTF-8 strings for the call.
#[no_mangle]
pub unsafe extern "C" fn fable2_move_niri_window(
    app_id: *const c_char,
    title: *const c_char,
    output: *const c_char,
) -> bool {
    if app_id.is_null() || title.is_null() || output.is_null() {
        return false;
    }
    let read = |ptr| unsafe { CStr::from_ptr(ptr).to_str() };
    match (read(app_id), read(title), read(output)) {
        (Ok(app_id), Ok(title), Ok(output)) => move_focused_window(app_id, title, output),
        _ => false,
    }
}

#[cfg(test)]
mod tests {
    use super::focused_id;

    #[test]
    fn should_require_the_fable_window_to_have_focus() {
        let response =
            "Window ID 42: (focused)\n  Title: \"Fable 2 Recompiled\"\n  App ID: \"fable2-rust\"\n";
        assert_eq!(
            focused_id(response, "fable2-rust", "Fable 2 Recompiled"),
            Some(42)
        );
        assert_eq!(
            focused_id(response, "other-app", "Fable 2 Recompiled"),
            None
        );
        assert_eq!(focused_id(response, "fable2-rust", "Other window"), None);
        assert_eq!(
            focused_id("No window is focused.", "fable2-rust", "Fable 2 Recompiled"),
            None
        );
    }
}
