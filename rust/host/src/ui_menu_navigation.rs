// GameFace stores every Lua number as an f32. Keep the intermediate
// arithmetic at that precision, including the separate interpolation steps.

use std::sync::OnceLock;
use std::time::Instant;

fn interpolate(start: f32, end: f32, progress: f32) -> f32 {
    start + (end - start) * progress
}

// Splitting the monotonic clock keeps sub-frame precision after the menu
// has been open for hours, even though GameFace passes numbers as f32.
fn clock() -> [f32; 2] {
    static ORIGIN: OnceLock<Instant> = OnceLock::new();
    let elapsed = ORIGIN.get_or_init(Instant::now).elapsed();
    [
        elapsed.as_secs() as f32,
        elapsed.subsec_nanos() as f32 * 1e-9,
    ]
}

fn render_sample(now: [f32; 2], started: [f32; 2], duration: f32) -> f64 {
    let elapsed =
        f64::from(now[0]) - f64::from(started[0]) + (f64::from(now[1]) - f64::from(started[1]));
    if duration <= 0.0 {
        1.0
    } else {
        (elapsed / f64::from(duration)).max(0.0)
    }
}

const SCROLL_DURATION: f32 = 0.108;

// Cubic Hermite interpolation with a flat tangent on arrival. Preserve the
// incoming speed when it points toward the new slot, within the monotone
// range. A reversal gets a gentler takeoff from the current position.
fn scroll_sample(progress: f64, start: f32, end: f32, duration: f32, velocity: f32) -> [f32; 3] {
    let distance = f64::from(end) - f64::from(start);
    if progress >= 1.0 {
        return [end, 1.0, 0.0];
    }
    if distance == 0.0 {
        return [end, 0.0, 0.0];
    }
    let incoming = f64::from(velocity) * f64::from(duration) / distance;
    let tangent = if incoming < 0.0 {
        1.0
    } else if incoming > 0.0 {
        incoming.min(2.5)
    } else {
        1.8
    };
    let t = progress;
    let fraction = t * (tangent + t * ((3.0 - 2.0 * tangent) + t * (tangent - 2.0)));
    let derivative = (1.0 - t) * (tangent + t * (6.0 - 3.0 * tangent));
    let position = f64::from(start) + distance * fraction;
    [
        position as f32,
        0.0,
        (distance * derivative / f64::from(duration)) as f32,
    ]
}

fn navigate(args: &[f32], results: &mut [f32; 3]) -> u32 {
    match args {
        // Tuning for fast_menu_navigation.
        [0.0] => {
            *results = [0.06, 0.20, 0.105];
            3
        }
        // CanNavigate and DoNavigate in scripts/gameface/guiinput.lua.
        [1.0, elapsed, interval] => {
            results[0] = u8::from(elapsed >= interval).into();
            1
        }
        [2.0, count, interval, subsequent] => {
            let count = count + 1.0;
            *results = [
                0.0,
                count,
                if count > 1.0 { *subsequent } else { *interval },
            ];
            3
        }
        // UpdateInput. A released stick and no held direction reset the delay.
        [3.0, elapsed, clamp, delta, x, y, threshold, held, count, interval, first] => {
            *results = if x.abs() < *threshold && y.abs() < *threshold && *held == 0.0 {
                [*first, 0.0, *first]
            } else {
                let elapsed = if elapsed < clamp {
                    elapsed + delta
                } else {
                    *elapsed
                };
                [elapsed, *count, *interval]
            };
            3
        }
        // ProcessAnimationList. The caller owns the queue and starts GameFace
        // animations in order, stopping at the first set that is still waiting.
        [4.0, now, started, delay] => {
            results[0] = if *delay > 0.0 && *started < 0.0 {
                1.0 // Start a delayed set and leave it in the queue.
            } else if *started > 0.0 {
                if *delay < now - started {
                    2.0 // The delay has elapsed. Remove this set on commit.
                } else {
                    0.0 // Still waiting. Defer removal of the processed prefix.
                }
            } else {
                3.0 // Start immediately and remove this set on commit.
            };
            1
        }
        // UpdateAnimations. Completion uses a strict comparison, so an
        // animation at exactly its end still publishes one final sample.
        [5.0, now, started, duration, start, end] => {
            let progress = (now - started) / duration;
            let finished = progress > 1.0;
            results[0] = interpolate(*start, *end, if finished { 1.0 } else { progress });
            results[1] = u8::from(finished).into();
            2
        }
        // Show the first position sample in the same frame as the selection.
        [6.0, started, duration, start, end] if *duration > 0.0 => {
            let elapsed = duration.min(1.0_f32 / 120.0);
            results[0] = started - elapsed;
            results[1] = interpolate(*start, *end, elapsed / duration);
            2
        }
        [7.0] => {
            results[..2].copy_from_slice(&clock());
            2
        }
        [10.0, now_s, now_frac, start_s, start_frac, duration, start, end] => {
            let progress = render_sample([*now_s, *now_frac], [*start_s, *start_frac], *duration);
            let finished = progress >= 1.0;
            results[0] = if finished {
                *end
            } else {
                interpolate(*start, *end, progress as f32)
            };
            results[1] = u8::from(finished).into();
            2
        }
        [12.0] => {
            results[0] = SCROLL_DURATION;
            1
        }
        [12.0, now_s, now_frac, start_s, start_frac, duration, start, end, velocity] => {
            let progress = render_sample([*now_s, *now_frac], [*start_s, *start_frac], *duration);
            *results = scroll_sample(progress, *start, *end, *duration, *velocity);
            3
        }
        _ => 0,
    }
}

/// The GameFace adapter supplies at most eleven numeric arguments and space
/// for three results. This function never holds references to guest state.
#[no_mangle]
pub unsafe extern "C" fn fable2_menu_navigation(
    args: *const f32,
    count: u32,
    results: *mut f32,
) -> u32 {
    if args.is_null() || results.is_null() || !(1..=11).contains(&count) {
        return 0;
    }
    let mut output = [0.0; 3];
    let args = unsafe { std::slice::from_raw_parts(args, count as usize) };
    let written = navigate(args, &mut output);
    unsafe { std::ptr::copy_nonoverlapping(output.as_ptr(), results, written as usize) };
    written
}

#[cfg(test)]
mod tests {
    use super::navigate;

    #[test]
    fn test_should_preserve_delay_and_completion_boundaries() {
        let mut out = [0.0; 3];
        for (started, delay, expected) in [
            (-1.0, 0.0, 3.0),
            (-1.0, 0.25, 1.0),
            (0.75, 0.25, 0.0),
            (0.75, 0.125, 2.0),
        ] {
            assert_eq!(navigate(&[4.0, 1.0, started, delay], &mut out), 1);
            assert_eq!(out[0], expected);
        }
        for (now, value, finished) in [(1.125, 20.0, 0.0), (1.25, 30.0, 0.0), (1.5, 30.0, 1.0)] {
            assert_eq!(navigate(&[5.0, now, 1.0, 0.25, 10.0, 30.0], &mut out), 2);
            assert_eq!(out[..2], [value, finished]);
        }
    }

    #[test]
    fn test_should_reset_repeat_on_release_and_keep_the_next_interval_when_held() {
        let mut out = [0.0; 3];
        let frame = [3.0, 0.10, 0.50, 0.01, 0.0, 0.0, 0.25, 0.0, 4.0, 0.105, 0.20];
        assert_eq!(navigate(&frame, &mut out), 3);
        assert_eq!(out, [0.20, 0.0, 0.20]);
        let mut held = frame;
        held[5] = -0.25;
        assert_eq!(navigate(&held, &mut out), 3);
        assert_eq!(out, [0.10_f32 + 0.01, 4.0, 0.105]);
        assert_eq!(navigate(&[2.0, 0.0, 0.20, 0.105], &mut out), 3);
        assert_eq!(out, [0.0, 1.0, 0.20]);
        assert_eq!(navigate(&[2.0, 1.0, 0.20, 0.105], &mut out), 3);
        assert_eq!(out, [0.0, 2.0, 0.105]);
    }

    #[test]
    fn test_scroll_curve_leaves_quickly_and_lands_without_overshoot() {
        use super::{scroll_sample, SCROLL_DURATION};

        for (start, end) in [(-45.0, 20.0), (20.0, -45.0)] {
            let direction = (end - start) / 65.0;
            for velocity in [
                0.0,
                200.0 * direction,
                4000.0 * direction,
                -700.0 * direction,
            ] {
                let mut last = start;
                for frame in 0..=14 {
                    let progress = f64::from(frame) / (120.0 * f64::from(SCROLL_DURATION));
                    let [value, done, speed] =
                        scroll_sample(progress, start, end, SCROLL_DURATION, velocity);
                    assert!((value - last) * direction >= 0.0);
                    assert!((end - value) * direction >= 0.0);
                    assert!(speed * direction >= 0.0);
                    if done == 1.0 {
                        assert_eq!([value, speed], [end, 0.0]);
                    }
                    last = value;
                }
                assert_eq!(last, end);
            }
        }
        let [middle, ..] = scroll_sample(0.32, 0.0, 60.0, SCROLL_DURATION, 0.0);
        assert!(middle > 30.0);
    }

    #[test]
    fn test_retarget_starts_at_the_present_position_and_carries_forward_speed() {
        use super::{scroll_sample, SCROLL_DURATION};

        let [position, _, velocity] = scroll_sample(0.32, -45.0, 20.0, SCROLL_DURATION, 0.0);
        let [start, _, speed] = scroll_sample(0.0, position, 85.0, SCROLL_DURATION, velocity);
        assert_eq!(start, position);
        assert!((speed - velocity).abs() < 0.001);
        let [start, _, speed] = scroll_sample(0.0, position, -45.0, SCROLL_DURATION, velocity);
        assert_eq!(start, position);
        assert!(speed < 0.0);
    }

    #[test]
    fn test_should_sample_equal_positions_at_equal_times_across_frame_rates() {
        const PERIODS: [f32; 4] = [1.0 / 30.0, 1.0 / 60.0, 1.0 / 120.0, 1.0 / 165.0];
        let mut out = [0.0; 3];
        for period in PERIODS {
            for frame in 1..=12 {
                let elapsed = frame as f32 * period;
                let second = (0.98 + elapsed).floor();
                let fraction = 0.98 + elapsed - second;
                assert_eq!(
                    navigate(
                        &[
                            10.0,
                            36000.0 + second,
                            fraction,
                            36000.0,
                            0.98,
                            0.06,
                            0.0,
                            60.0
                        ],
                        &mut out
                    ),
                    2
                );
                assert!((out[0] - (elapsed * 1000.0).min(60.0)).abs() < 0.001);
                assert_eq!(out[1], if elapsed >= 0.06 { 1.0 } else { 0.0 });
            }
        }
    }
}
