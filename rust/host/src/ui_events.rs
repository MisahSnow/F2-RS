//! Event history and ownership of the currently displayed book canvas.

use std::collections::HashMap;
use std::sync::atomic::{AtomicU32, Ordering};
use std::sync::{Mutex, OnceLock};

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Event {
    last_ms: i64,
    bursts: i32,
}

impl Default for Event {
    fn default() -> Self {
        Self {
            last_ms: -1,
            bursts: 0,
        }
    }
}

fn registry() -> &'static Mutex<HashMap<Vec<u8>, Event>> {
    static EVENTS: OnceLock<Mutex<HashMap<Vec<u8>, Event>>> = OnceLock::new();
    EVENTS.get_or_init(Mutex::default)
}

fn event_name(message: &[u8]) -> Option<&[u8]> {
    let name = message.strip_prefix(b"fireEvent: ")?;
    let end = name
        .iter()
        .rposition(|byte| !matches!(byte, b'\r' | b'\n' | b' '))?;
    Some(&name[..=end])
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_record_event(
    message: *const u8,
    length: usize,
    clock: unsafe extern "C" fn() -> i64,
) {
    if length == 0 {
        return;
    }
    let Some(name) = event_name(std::slice::from_raw_parts(message, length)) else {
        return;
    };
    let mut events = registry().lock().unwrap_or_else(|error| error.into_inner());
    let now = clock();
    if let Some(event) = events.get_mut(name) {
        if now - event.last_ms >= 50 {
            event.bursts = event.bursts.saturating_add(1);
        }
        event.last_ms = now;
    } else {
        events.insert(
            name.to_vec(),
            Event {
                last_ms: now,
                bursts: 1,
            },
        );
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_query_event(name: *const u8, length: usize) -> Event {
    if length == 0 {
        return Event::default();
    }
    let name = std::slice::from_raw_parts(name, length);
    let events = registry().lock().unwrap_or_else(|error| error.into_inner());
    events.get(name).copied().unwrap_or_default()
}

#[repr(u32)]
pub enum BookEvent {
    Unhandled,
    Handled,
    Open,
    Close,
    Reset,
}

fn read_owner(text: &[u8]) -> Option<u32> {
    let digits = text.iter().take_while(|byte| byte.is_ascii_digit()).count();
    let id: u32 = std::str::from_utf8(&text[..digits]).ok()?.parse().ok()?;
    (id != 0).then_some(id)
}

fn book_event(message: &[u8], owner: &AtomicU32) -> BookEvent {
    if let Some(text) = message.strip_prefix(b"[book-enter]") {
        if let Some(id) = read_owner(text) {
            owner.store(id, Ordering::SeqCst);
            return BookEvent::Open;
        }
        return BookEvent::Handled;
    }
    if let Some(text) = message.strip_prefix(b"[book-exit]") {
        if let Some(id) = read_owner(text) {
            if owner
                .compare_exchange(id, 0, Ordering::SeqCst, Ordering::SeqCst)
                .is_ok()
            {
                return BookEvent::Close;
            }
        }
        return BookEvent::Handled;
    }
    if message.starts_with(b"[overlay-enter]")
        || message.starts_with(b"fireEvent: FINISHED_TRANSITIONING_TO_GAME")
    {
        owner.store(0, Ordering::SeqCst);
        return BookEvent::Reset;
    }
    BookEvent::Unhandled
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_book_event(message: *const u8, length: usize) -> BookEvent {
    static OWNER: AtomicU32 = AtomicU32::new(0);
    if length == 0 {
        return BookEvent::Unhandled;
    }
    book_event(std::slice::from_raw_parts(message, length), &OWNER)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn exiting_a_parent_keeps_the_child_book_canvas() {
        let owner = AtomicU32::new(0);
        assert!(matches!(
            book_event(b"[book-enter]42", &owner),
            BookEvent::Open
        ));
        assert!(matches!(
            book_event(b"[book-enter]43", &owner),
            BookEvent::Open
        ));
        assert!(matches!(
            book_event(b"[book-exit]42", &owner),
            BookEvent::Handled
        ));
        assert_eq!(owner.load(Ordering::Relaxed), 43);
        assert!(matches!(
            book_event(b"[book-exit]43", &owner),
            BookEvent::Close
        ));
        assert_eq!(owner.load(Ordering::Relaxed), 0);
    }
}
