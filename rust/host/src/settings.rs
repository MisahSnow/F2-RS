//! Locate an edit in the host's line-oriented settings file.

#[repr(C)]
#[derive(Debug, PartialEq, Eq)]
pub struct SettingEdit {
    start: usize,
    end: usize,
    kind: u32,
    crlf: bool,
}

const REPLACE: u32 = 0;
const INSERT: u32 = 1;
const APPEND_SECTION: u32 = 2;

fn find_edit(text: &[u8], section: &[u8], key: &[u8]) -> SettingEdit {
    let crlf = text.windows(2).any(|pair| pair == b"\r\n");
    let mut position = 0;
    let mut body = None;
    for raw in text.split_inclusive(|&byte| byte == b'\n') {
        let start = position;
        position += raw.len();
        let line = raw.strip_suffix(b"\n").unwrap_or(raw);
        let line = line.strip_suffix(b"\r").unwrap_or(line);
        if body.is_none() {
            if line
                .strip_prefix(b"[")
                .and_then(|line| line.strip_prefix(section))
                .is_some_and(|tail| tail.starts_with(b"]"))
            {
                body = Some(position);
            }
            continue;
        }
        if line.starts_with(b"[") {
            break;
        }
        let name = skip_horizontal_space(line);
        if name
            .strip_prefix(key)
            .is_some_and(|rest| skip_horizontal_space(rest).starts_with(b"="))
        {
            return SettingEdit {
                start,
                end: start + line.len(),
                kind: REPLACE,
                crlf,
            };
        }
    }
    if let Some(start) = body {
        SettingEdit {
            start,
            end: start,
            kind: INSERT,
            crlf,
        }
    } else {
        SettingEdit {
            start: text.len(),
            end: text.len(),
            kind: APPEND_SECTION,
            crlf,
        }
    }
}

fn skip_horizontal_space(text: &[u8]) -> &[u8] {
    let start = text
        .iter()
        .position(|byte| !matches!(byte, b' ' | b'\t'))
        .unwrap_or(text.len());
    &text[start..]
}

unsafe fn bytes<'a>(ptr: *const u8, len: usize) -> &'a [u8] {
    if len == 0 {
        &[]
    } else {
        std::slice::from_raw_parts(ptr, len)
    }
}

// Caller provides readable byte strings. Offsets refer to the original bytes
// for one C++ string replacement.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_setting_edit(
    text: *const u8,
    text_len: usize,
    section: *const u8,
    section_len: usize,
    key: *const u8,
    key_len: usize,
) -> SettingEdit {
    find_edit(
        bytes(text, text_len),
        bytes(section, section_len),
        bytes(key, key_len),
    )
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn preserve_native_line_endings_and_key_boundaries() {
        let text = b"[input]\r\nmode_suffix = 0\r\n\tmode = 1\r\n[other]\r\nmode = 2\r\n";
        let edit = find_edit(text, b"input", b"mode");
        assert_eq!(edit.kind, REPLACE);
        assert!(edit.crlf);
        assert_eq!(&text[edit.start..edit.end], b"\tmode = 1");
        let next_key = find_edit(text, b"input", b"new");
        assert_eq!(next_key.kind, INSERT);
        assert_eq!(next_key.start, b"[input]\r\n".len());
    }

    #[test]
    fn insert_into_empty_section_or_append_section() {
        assert_eq!(find_edit(b"[input]\n[other]", b"input", b"mode").start, 8);
        assert_eq!(find_edit(b"[input]", b"input", b"mode").kind, INSERT);
        assert_eq!(
            find_edit(b"[input_extra]", b"input", b"mode").kind,
            APPEND_SECTION
        );
        assert_eq!(find_edit(b"", b"input", b"mode").kind, APPEND_SECTION);
    }
}
