#[repr(C)]
#[derive(Debug, Default, PartialEq, Eq)]
pub struct FrameStats {
    percentile: i32,
    longest: i32,
    hitches: usize,
}

// The caller provides len initialized intervals in writable storage. The window
// is about to be cleared, so in-place selection can reorder its samples.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_frame_stats(intervals: *mut i32, len: usize) -> FrameStats {
    if len == 0 {
        return FrameStats::default();
    }
    let data = std::slice::from_raw_parts_mut(intervals, len);
    let mut longest = data[0];
    let mut hitches = 0;
    for &interval in data.iter() {
        longest = longest.max(interval);
        hitches += usize::from(interval > 50_000);
    }
    let rank = len - 1 - (len - 1) / 100;
    let (_, percentile, _) = data.select_nth_unstable(rank);
    FrameStats {
        percentile: *percentile,
        longest,
        hitches,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn percentile_has_original_rank_and_strict_hitch_threshold() {
        for count in [0usize, 1, 99, 100, 101, 199, 200, 201, 2048] {
            let expected = FrameStats {
                percentile: (count * 99 / 100) as i32,
                longest: count.saturating_sub(1) as i32,
                hitches: 0,
            };
            let mut data: Vec<_> = (0..count as i32).rev().collect();
            assert_eq!(
                unsafe { fable2_host_frame_stats(data.as_mut_ptr(), data.len()) },
                expected
            );
        }
        let mut data = [50_001, 49_999, 50_000, i32::MIN];
        let stats = unsafe { fable2_host_frame_stats(data.as_mut_ptr(), data.len()) };
        assert_eq!(
            stats,
            FrameStats {
                percentile: 50_001,
                longest: 50_001,
                hitches: 1
            }
        );
    }
}
