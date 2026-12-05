#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Extent {
    width: u32,
    height: u32,
}

const ORIGINAL_ASPECT: f32 = 16.0 / 9.0;
const ORIGINAL_REFERENCE: f32 = 4.0 / 3.0;
const MIN_ASPECT: f32 = 5.0 / 4.0;
const MAX_ASPECT: f32 = 4.0;

#[repr(C)]
#[derive(Debug, PartialEq)]
pub struct Presentation {
    aspect: f32,
    reference: f32,
    width: u16,
    height: u16,
}

#[no_mangle]
pub extern "C" fn fable2_host_presentation(
    width: u32,
    height: u32,
    forced: f32,
    book: bool,
    video: bool,
) -> Presentation {
    let requested = if forced > 0.0 {
        forced
    } else {
        width as f32 / height as f32
    };
    let (width, height) = if book || video {
        (16, 9)
    } else if requested < MIN_ASPECT {
        (5, 4)
    } else if requested > MAX_ASPECT {
        (4, 1)
    } else {
        (0, 0)
    };
    let aspect = if book {
        ORIGINAL_ASPECT
    } else {
        requested.clamp(MIN_ASPECT, MAX_ASPECT)
    };
    let (aspect, reference) = if (aspect - ORIGINAL_ASPECT).abs() < 0.005 {
        (ORIGINAL_ASPECT, ORIGINAL_REFERENCE)
    } else {
        (aspect, aspect * 0.75)
    };
    Presentation {
        aspect,
        reference,
        width,
        height,
    }
}

fn decimal(axis: &[u8]) -> Option<u32> {
    if axis.is_empty() {
        return None;
    }
    axis.iter().try_fold(0u32, |number, &byte| {
        let digit = byte.wrapping_sub(b'0');
        if digit > 9 {
            return None;
        }
        number.checked_mul(10)?.checked_add(u32::from(digit))
    })
}

fn parse_resolution(text: &[u8]) -> Option<Extent> {
    let mut axes = text.splitn(2, |c| matches!(c, b'x' | b'X'));
    let width = decimal(axes.next()?)?;
    let height = decimal(axes.next()?)?;
    (width >= 320 && height >= 240).then_some(Extent { width, height })
}

// Called with a non-null, valid buffer, including for nonempty invalid arguments.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_parse_resolution(text: *const u8, len: usize) -> Extent {
    if len == 0 {
        return Extent::default();
    }
    parse_resolution(std::slice::from_raw_parts(text, len)).unwrap_or_default()
}

#[no_mangle]
pub extern "C" fn fable2_host_axis_scale(pixels: u32, limit: u32) -> u32 {
    (1..=7)
        .find(|scale| pixels.is_multiple_of(*scale) && pixels / scale <= limit)
        .unwrap_or(0)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn odd_resolutions_and_overflow() {
        assert_eq!(
            parse_resolution(b"02559X1439"),
            Some(Extent {
                width: 2559,
                height: 1439
            })
        );
        assert_eq!(
            parse_resolution(b"4294967295x240"),
            Some(Extent {
                width: u32::MAX,
                height: 240
            })
        );
        for invalid in [
            b"4294967296x240".as_slice(),
            b"319x240",
            b"320x239",
            b" 320x240",
            b"320x+240",
            b"320x240x",
        ] {
            assert_eq!(parse_resolution(invalid), None);
        }
        assert_eq!(fable2_host_axis_scale(3440, 1280), 4);
        assert_eq!(fable2_host_axis_scale(2160, 720), 3);
        assert_eq!(fable2_host_axis_scale(3443, 1280), 0);
    }

    #[test]
    fn fitted_layouts() {
        let narrow = fable2_host_presentation(1080, 1920, 0.0, false, false);
        assert_eq!((narrow.width, narrow.height, narrow.aspect), (5, 4, 1.25));
        let movie = fable2_host_presentation(3440, 1440, 0.0, false, true);
        assert_eq!(
            (movie.width, movie.height, movie.aspect),
            (16, 9, 3440.0 / 1440.0)
        );
        let book = fable2_host_presentation(3440, 1440, 0.0, true, false);
        assert_eq!(
            (book.aspect, book.reference),
            (ORIGINAL_ASPECT, ORIGINAL_REFERENCE)
        );
    }
}
