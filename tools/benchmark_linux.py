#!/usr/bin/env python3
"""Run the Old Town benchmark in a private Gamescope display."""

import argparse
import csv
from datetime import datetime
import errno
import fcntl
import hashlib
import io
import json
import math
import os
from pathlib import Path
import re
import shutil
import signal
import statistics
import subprocess
import time

from PIL import Image, ImageOps


PROJECT = Path(__file__).resolve().parents[1]
ORIGINAL = PROJECT.parent / "Fable-2-Recomp"
WORK = PROJECT / "out/hidden-benchmarks"
SIZE = (1720, 720)
STATS = re.compile(
    r"^(\d\d:\d\d:\d\d) ([\d.]+) fps over ([\d.]+) s, slowest frame ([\d.]+) ms "
    r".*?(\d+) of (\d+) frames over 33 ms; host presented ([\d.]+)/s"
    r"(?:; GPU work ([\d.]+) ms)?"
)
OBJECTIVE = re.compile(r"follow\s+(?:rose|the\s+glowing\s+trail)")
VIDEO = re.compile(r"\[(\S+ \S+)\].*?\[fit-window\] video (started|ended)")
MAIN_LOOP = re.compile(
    r"^(\d\d:\d\d:\d\d).*?mainloop rate=[\d.]+/s low1%=([\d.]+) "
    r"worst=([\d.]+)ms hitches>50ms=(\d+)",
    re.MULTILINE,
)
CROWD_POSITION = re.compile(r"^\[lua\] pos (-?[\d.]+) (-?[\d.]+) (-?[\d.]+)$", re.MULTILINE)
CROWD_WALK_MS = 7300
CROWD_HOLD_MS = 3000
CROWD_FRAME_TARGET_MS = 16


def prepare(args, run):
    game = run / "game"
    game.mkdir()
    for item in ("fable_2", "librexruntime.so", "librexgpu-xenos.so",
                 "fable_2.toml", "fable2_config.toml"):
        shutil.copy2(args.build / item, game / item)
    shutil.copytree(args.build / "assets", game / "assets")
    shutil.copytree(args.saves, game / "saves")
    cache = args.cache
    if cache and cache.is_dir():
        shutil.copytree(cache, game / "cache")

    config = game / "fable2_config.toml"
    source = config.read_text(encoding="utf-8")
    source, count = re.subn(r"^skip_intro_videos\s*=\s*(true|false)", "skip_intro_videos = true",
                            source, flags=re.MULTILINE)
    if count != 1:
        raise ValueError("The benchmark needs the game's skip_intro_videos setting.")
    config.write_text(source, encoding="utf-8")

    content = run / "content"
    content.mkdir()
    (content / "console").mkdir()
    shutil.copy2(args.content / "default.xex", content / "default.xex")
    source_data = args.content / "data"

    def copy_asset(src, dest):
        relative = Path(src).relative_to(source_data)
        # Script staging can update these files during startup.
        if relative.name == "dir.manifest" or relative.parts[:2] == ("scripts", "recomp"):
            return shutil.copy2(src, dest)
        try:
            return os.link(src, dest)
        except OSError as error:
            if error.errno != errno.EXDEV:
                raise
            return shutil.copy2(src, dest)

    shutil.copytree(source_data, content / "data", copy_function=copy_asset)
    return game, content


def capture(node, path, width=SIZE[0], height=SIZE[1]):
    subprocess.run(
        ["gst-launch-1.0", "-q", "pipewiresrc", f"path={node}", "num-buffers=1", "!",
         "videoconvert", "!", "videoscale", "!", f"video/x-raw,width={width},height={height}",
         "!", "pngenc", "!", "filesink", f"location={path}"],
        check=True, timeout=9, stdout=subprocess.DEVNULL,
    )


def ocr(image, box=None, mode=11, characters=None):
    if box is not None:
        image = image.crop(box)
        image = ImageOps.autocontrast(ImageOps.grayscale(image))
        image = image.resize((image.width * 3, image.height * 3), Image.Resampling.LANCZOS)
    payload = io.BytesIO()
    image.save(payload, format="PNG")
    options = ["-c", f"tessedit_char_whitelist={characters}"] if characters else []
    return subprocess.run(
        ["tesseract", "stdin", "stdout", "--psm", str(mode), *options],
        input=payload.getvalue(), capture_output=True, timeout=6, check=True,
    ).stdout.decode().lower()


def read_objective(frame, crowd=False):
    box = (550, 31, 1170, 59) if crowd else (628, 31, 1083, 59)
    banner = frame.crop(box).convert("L")
    banner = banner.resize((banner.width * 2, banner.height * 2), Image.Resampling.LANCZOS)
    native = ocr(ImageOps.expand(banner, 6, fill=banner.getpixel((0, 0))), mode=7)
    if OBJECTIVE.search(native):
        return native
    mask = banner.point(lambda value: 255 if value > 150 else 0)
    return ocr(ImageOps.expand(mask, 6), mode=7)


def read_crowd_prompt(frame):
    # The 1280x720 route capture uses the copied save's controller prompts.
    # Read the face of the LT icon without its surrounding glow and artwork.
    icon = ImageOps.autocontrast(frame.crop((621, 633, 654, 661)).convert("L"))
    icon = icon.resize((198, 168), Image.Resampling.BICUBIC)
    mask = icon.point(lambda value: 255 if value > 105 else 0)
    return ocr(ImageOps.expand(mask, 36, fill=255), mode=7, characters="LT").strip()


def send_input(console, commands):
    if (console / "in.txt").exists():
        return False
    pending = console / ".input"
    pending.write_text(commands + "\n")
    pending.replace(console / "in.txt")
    return True


def pad(console, button, duration):
    return send_input(console, f"pad hold {button}\nwait {duration}ms\npad off")


def wait_for_stream(process, log):
    deadline = time.monotonic() + 20
    while process.poll() is None and time.monotonic() < deadline:
        match = re.search(r"stream available on node ID: (\d+)", log.read_text(errors="replace"))
        if match:
            return match[1]
        time.sleep(.2)
    raise RuntimeError(f"Gamescope PipeWire capture is unavailable. See {log}.")


def wait_for_rose(process, node, run, game, content, crowd=False):
    console = content / "console"
    log = game / "logs/fable_2_001.log"
    probe = run / "probe.png"
    stage = "title"
    deadline = time.monotonic() + 240
    last_input = -10.0
    stable_objective = 0
    title_menu_seen_at = None
    video_skip_attempted = False
    skip_seconds = None
    while process.poll() is None and time.monotonic() < deadline:
        capture(node, probe)
        with Image.open(probe) as opened:
            frame = opened.convert("RGB")
        now = time.monotonic()
        if stage == "title":
            selected = ocr(frame, (245, 171, 620, 218), 7)
            if "new game" in selected or "continue" in selected:
                stage = "menu"
                shutil.copy2(probe, run / "menu.png")
            elif log.is_file() and "fireEvent: END_STARTED" in log.read_text(errors="replace"):
                # Each private launch starts on New Game. A title label can fall
                # outside the OCR crop when the game and display aspects differ.
                if title_menu_seen_at is None:
                    title_menu_seen_at = now
                elif now - title_menu_seen_at >= 1.8 and pad(console, "Down", 120):
                    shutil.copy2(probe, run / "menu.png")
                    stage = "continue-row"
                    last_input = now
            elif now - last_input >= 3:
                title = ocr(frame, (680, 360, 1070, 432), 6)
                if "start" in title and pad(console, "A", 210):
                    last_input = now
        if stage == "menu" and now - last_input >= 1.5:
            selected = ocr(frame, (245, 171, 620, 218), 7)
            if "continue" in selected and pad(console, "A", 210):
                print("Selected Continue on the copied save.", flush=True)
                shutil.copy2(probe, run / "continue.png")
                stage = "old-town"
                last_input = now
            elif "new game" in selected and pad(console, "Down", 75):
                last_input = now

        if stage == "continue-row" and now - last_input >= 0.8 and pad(console, "A", 120):
            shutil.copy2(probe, run / "continue.png")
            stage = "old-town"
            last_input = now

        if stage == "old-town":
            lines = log.read_text(errors="replace") if log.is_file() else ""
            events = VIDEO.findall(lines)
            if events and events[-1][1] == "started" and now - last_input >= 2:
                if not video_skip_attempted and pad(console, "Start", 200):
                    video_skip_attempted = True
                    print("Requested the Bink movie skip with Start.", flush=True)
                    shutil.copy2(probe, run / "video-before-skip.png")
            if video_skip_attempted and len(events) >= 2 and events[-1][1] == "ended":
                if skip_seconds is None:
                    began, ended = [datetime.fromisoformat(stamp) for stamp, _ in events[-2:]]
                    skip_seconds = (ended - began).total_seconds()
                    if skip_seconds > 15:
                        raise RuntimeError(f"The startup movie played for {skip_seconds:.1f} seconds.")
                    print(f"The startup movie ended after {skip_seconds:.1f} seconds.", flush=True)
                hud = read_objective(frame, crowd)
                stable_objective = stable_objective + 1 if OBJECTIVE.search(hud) else 0
                if stable_objective >= 2:
                    shutil.copy2(probe, run / "follow-rose.png")
                    (run / "objective.txt").write_text(hud)
                    print("Confirmed the trail objective after Rose's dialogue.", flush=True)
                    return skip_seconds
        time.sleep(1.1)
    raise RuntimeError(f"Could not confirm Follow Rose (last stage: {stage}). See {probe}.")


def approach_crowd(process, node, run, content):
    console = content / "console"
    output = console / "out.txt"
    offset = output.stat().st_size if output.exists() else 0
    # Start down the alley in the same direction on every launch. Stop before
    # the lock-on prompt so Murgo's crowd stays in view through each sample.
    commands = (
        "warp 182.242 116.151 50.818\nwait 1300ms\n"
        "warp 181.2 128.0 49.9\nwait 1500ms\n"
        "pad stick 0 27000 220\npos"
    )
    if not send_input(console, commands):
        raise RuntimeError("The game input queue is busy.")
    deadline = time.monotonic() + 35
    while process.poll() is None and time.monotonic() < deadline:
        if output.exists():
            with output.open() as log:
                log.seek(offset)
                match = CROWD_POSITION.search(log.read())
            if match:
                x, y, z = map(float, match.groups())
                if not (174 <= x <= 181 and 140 <= y <= 146 and 48 <= z <= 52):
                    raise RuntimeError(f"The hero stopped outside the crowd waypoint at {x}, {y}, {z}.")
                capture(node, run / "crowd.png", 1280, 720)
                print(f"Reached Murgo's crowd at {x}, {y}, {z}.", flush=True)
                return [x, y, z]
        time.sleep(0.2)
    raise RuntimeError("The game did not report a position near Murgo's crowd.")


def run_console_batch(console, commands, completion, timeout=30):
    output = console / "out.txt"
    offset = output.stat().st_size if output.exists() else 0
    if not send_input(console, "\n".join(commands)):
        raise RuntimeError("The game input queue is busy.")
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if output.exists():
            with output.open("rb") as handle:
                handle.seek(offset)
                reply = handle.read().decode(errors="replace")
            if completion.search(reply):
                return reply
        time.sleep(0.1)
    raise RuntimeError(f"The game did not finish the benchmark input batch. See {output}.")


def measure_crowd_route(node, run, content, settings, width=2560, refresh_hz=165):
    console = content / "console"
    run_console_batch(console, ["cvar log_guest_fps false",
                               "warp 182.242 116.151 50.818", "wait 1300ms",
                               "warp 181.2 128.0 49.9", "wait 2000ms", "echo route-ready"],
                      re.compile(r"^\[echo\] route-ready$", re.MULTILINE))
    completion = re.compile(r"^\[frametimes\] queued (\d+) rows for crowd-route\.csv$", re.MULTILINE)
    trace = console / "crowd-route.csv"
    prior_mtime = trace.stat().st_mtime_ns if trace.is_file() else None
    reply = run_console_batch(console, ["frametimes reset", f"pad stick 0 27000 {CROWD_WALK_MS}ms",
                                       f"wait {CROWD_HOLD_MS}ms",
                                       "frametimes dump crowd-route"], completion)
    rows_expected = int(completion.search(reply).group(1))
    reply += run_console_batch(console, ["pos", "campos", "echo endpoint-read"],
                               re.compile(r"^\[echo\] endpoint-read$", re.MULTILINE))
    (run / "route-console.txt").write_text(reply, encoding="utf-8")
    position = CROWD_POSITION.search(reply)
    if not position:
        raise RuntimeError("The game did not report the crowd route's endpoint.")
    x, y, z = map(float, position.groups())
    at_crowd = 172 <= x <= 182 and 143 <= y <= 152 and 48 <= z <= 52
    deadline = time.monotonic() + 8
    rows = []
    while time.monotonic() < deadline:
        if trace.is_file() and trace.stat().st_mtime_ns != prior_mtime:
            with trace.open(newline="") as handle:
                rows = list(csv.DictReader(handle))
            if len(rows) == rows_expected and rows and all(rows[-1].values()):
                break
        time.sleep(0.1)
    if (len(rows) != rows_expected or len(rows) < 100 or rows[0]["frame"] != "0" or
            not all(rows[-1].values())):
        raise RuntimeError(f"The route needs a complete per-frame trace. See {trace}.")
    shutil.copy2(trace, run / trace.name)
    endpoint = run / "route-end.png"
    capture(node, endpoint, 1280, 720)
    with Image.open(endpoint) as frame:
        prompt = read_crowd_prompt(frame)

    ranked = sorted(rows, key=lambda row: float(row["frame_ms"]))
    tail = ranked[-math.ceil(len(ranked) / 100):]
    slowest = [float(row["frame_ms"]) for row in tail]
    frame_times = [float(row["frame_ms"]) for row in ranked]
    if not all(math.isfinite(ms) and ms > 0 for ms in frame_times):
        raise RuntimeError(f"The route contains invalid frame intervals. See {trace}.")
    tail_mean = statistics.mean(slowest)
    p99 = frame_times[math.ceil(len(frame_times) * 0.99) - 1]
    p999 = frame_times[math.ceil(len(frame_times) * 0.999) - 1]
    tail_count = math.ceil(len(frame_times) / 1000)
    tail_point_one = statistics.mean(frame_times[-tail_count:])
    endpoint_verified = at_crowd and prompt == "lt"
    met_target = endpoint_verified and tail_point_one <= CROWD_FRAME_TARGET_MS
    result = {
        "scene": "Bowerstone Old Town, walking to Murgo's crowd and holding the view",
        "display": f"Headless Gamescope, {width}×1440, {refresh_hz} Hz",
        "cvars": settings,
        "crowd_walk_ms": CROWD_WALK_MS,
        "crowd_hold_ms": CROWD_HOLD_MS,
        "crowd_position": [x, y, z],
        "crowd_waypoint_reached": at_crowd,
        "crowd_lock_on_prompt": prompt == "lt",
        "frames": len(rows),
        "duration_s": round(sum(frame_times) / 1000, 3),
        "average_fps": round(1000 / statistics.mean(frame_times), 2),
        "p99_frame_ms": p99,
        "slowest_1pct_mean_ms": round(tail_mean, 3),
        "one_percent_low_fps": round(1000 / tail_mean, 2),
        "p99_9_frame_ms": p999,
        "slowest_0_1pct_frames": tail_count,
        "slowest_0_1pct_mean_ms": round(tail_point_one, 3),
        "point_one_percent_low_fps": round(1000 / tail_point_one, 2),
        "met_0_1pct_target": met_target,
        "worst_frame_ms": frame_times[-1],
        "frames_over_16_ms": sum(frame_ms > CROWD_FRAME_TARGET_MS for frame_ms in frame_times),
        "met_1pct_target": endpoint_verified and tail_mean <= CROWD_FRAME_TARGET_MS,
        "met_frame_target": met_target,
        "slowest_frames": tail,
    }
    (run / "route-result.json").write_text(json.dumps(result, indent=2) + "\n")
    if not at_crowd:
        raise RuntimeError(f"The hero stopped outside the crowd waypoint at {x}, {y}, {z}.")
    if prompt != "lt":
        raise RuntimeError(f"The endpoint did not show the crowd's LT prompt. See {endpoint}.")
    print(json.dumps({key: value for key, value in result.items() if key != "slowest_frames"},
                     indent=2), flush=True)


def measure(args, process, node, game, run, skip_seconds, settings, crowd_position):
    time.sleep(args.warmup)
    log = game / "perf_log.txt"
    offset = log.stat().st_size
    with (run / "gpu-processes.log").open("w") as gpu_log:
        monitor = shutil.which("nvidia-smi")
        sampler = subprocess.Popen(
            [monitor, "pmon", "-o", "T", "-c", str(args.seconds + 1)],
            stdout=gpu_log, stderr=subprocess.STDOUT,
        ) if monitor else None
        start = datetime.now()
        try:
            process.wait(timeout=args.seconds)
        except subprocess.TimeoutExpired:
            pass
        else:
            raise RuntimeError("The game exited during the benchmark.")
        finally:
            end = datetime.now()
            if sampler:
                sampler.terminate()
                sampler.wait(timeout=4)
    width = 2560 if args.crowd else 3440
    capture(node, run / "after-sample.png", width, 1440)

    def complete_window(stamp, seconds):
        current = datetime.combine(end.date(), datetime.strptime(stamp, "%H:%M:%S").time())
        if current > end and start.date() != end.date():
            current = current.replace(year=start.year, month=start.month, day=start.day)
        return seconds < (current - start).total_seconds() and current <= end

    with log.open(errors="replace") as handle:
        handle.seek(offset)
        windows = []
        for line in handle:
            match = STATS.match(line)
            if match is None:
                continue
            stamp, fps, seconds, worst, slow, frames, presents, gpu = match.groups()
            if not complete_window(stamp, float(seconds)):
                continue
            windows.append(dict(time=stamp, fps=float(fps), worst_ms=float(worst),
                                frames_over_33_ms=int(slow), frames=int(frames),
                                presents_per_second=float(presents),
                                gpu_ms=float(gpu) if gpu is not None else None))
    if len(windows) < 2:
        raise RuntimeError("Fewer than two complete frame timing windows were recorded.")
    loop_windows = []
    for match in MAIN_LOOP.finditer((game / "fps_meter.log").read_text()):
        stamp, low, worst, hitches = match.groups()
        if complete_window(stamp, 5):
            loop_windows.append(dict(time=stamp, low_1pct_fps=float(low),
                                     worst_ms=float(worst), hitches_over_50_ms=int(hitches)))
    result = {
        "scene": "Bowerstone Old Town, stationary before Murgo's crowd interaction" if args.crowd else
                 "Bowerstone Old Town, Follow Rose",
        "display": f"Headless Gamescope, {width}×1440, {getattr(args, 'refresh_hz', 165)} Hz",
        "cvars": settings,
        "startup_movie_seconds": skip_seconds,
        "median_fps": round(statistics.median(row["fps"] for row in windows), 2),
        "minimum_window_fps": min(row["fps"] for row in windows),
        "worst_frame_ms": max(row["worst_ms"] for row in windows),
        "windows": windows,
        "main_loop_windows": loop_windows,
    }
    if crowd_position is not None:
        result["crowd_position"] = crowd_position
    (run / "result.json").write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result, indent=2), flush=True)


def set_cvars(console, settings):
    if not settings:
        return
    output = console / "out.txt"
    offset = output.stat().st_size if output.exists() else 0
    commands = [f"cvar {name} {value}" for name, value in
                (setting.split("=", 1) for setting in settings)]
    if not send_input(console, "\n".join(commands)):
        raise RuntimeError("The game input queue is busy.")
    expected = {f"[cvar] {name} = {value}" for name, value in
                (setting.split("=", 1) for setting in settings)}
    deadline = time.monotonic() + 6
    while time.monotonic() < deadline:
        if output.exists():
            with output.open() as log:
                log.seek(offset)
                if expected.issubset(log.read().splitlines()):
                    return
        time.sleep(0.1)
    raise RuntimeError(f"The runtime did not confirm {', '.join(settings)}. See {output}.")


def run_benchmark(args, run):
    game, content = prepare(args, run)
    hashes = {}
    for filename in ("fable_2", "librexruntime.so", "librexgpu-xenos.so",
                     "fable_2.toml", "fable2_config.toml"):
        with (game / filename).open("rb") as artifact:
            hashes[filename] = hashlib.file_digest(artifact, "sha256").hexdigest()
    (run / "build-sha256.json").write_text(json.dumps(hashes, indent=2) + "\n")
    log = run / "gamescope.log"
    env = dict(os.environ)
    for item in ("DISPLAY", "WAYLAND_DISPLAY", "SDL_VIDEODRIVER", "MANGOHUD"):
        env.pop(item, None)
    width = "2560" if args.crowd else "3440"
    command = [
        "gamescope", "--backend", "headless", "--prefer-vk-device", "10de:2504",
        "-w", width, "-h", "1440", "-W", width, "-H", "1440", "-r", str(args.refresh_hz), "--",
        "env", "SDL_VIDEODRIVER=x11", "SDL_AUDIODRIVER=dummy", "SDL_JOYSTICK_HIDAPI=0",
        *([] if args.crowd_route else ["FABLE2_FPS_METER=1"]),
        str(game / "fable_2"), f"--game_data_root={content}",
        "--allow_game_relative_writes=false", "--log_guest_fps=true", "--log_perf_file=true",
        "--input_backend=nop", *[f"--{item}" for item in args.cvar],
    ]
    (run / "command.json").write_text(json.dumps(command, indent=2) + "\n")
    with log.open("w") as out:
        process = subprocess.Popen(command, cwd=game, env=env, stdout=out, stderr=subprocess.STDOUT,
                                   start_new_session=True)
        try:
            node = wait_for_stream(process, log)
            skip_seconds = wait_for_rose(process, node, run, game, content, args.crowd)
            if args.crowd_route:
                measure_crowd_route(node, run, content, args.cvar, int(width), args.refresh_hz)
                return
            crowd_position = approach_crowd(process, node, run, content) if args.crowd else None
            if not args.scene_only:
                if args.phase:
                    active_settings = dict(setting.split("=", 1) for setting in args.cvar)
                    for label, settings in args.phase:
                        print(f"Measuring {label} in the loaded scene.", flush=True)
                        phase = run / label
                        phase.mkdir()
                        set_cvars(content / "console", settings)
                        active_settings.update(setting.split("=", 1) for setting in settings)
                        measure(args, process, node, game, phase, skip_seconds,
                                [f"{name}={value}" for name, value in active_settings.items()],
                                crowd_position)
                else:
                    measure(args, process, node, game, run, skip_seconds, args.cvar, crowd_position)
                if args.walk:
                    if not send_input(content / "console", "pad stick 0 24576 90"):
                        raise RuntimeError("The game input queue is busy.")
                    time.sleep(0.4)
                    for index in range(3):
                        capture(node, run / f"walking-{index + 1}.png")
                        time.sleep(0.3)
                    capture(node, run / "after-walking.png", 3440, 1440)
        finally:
            if process.poll() is None:
                os.killpg(process.pid, signal.SIGTERM)
                try:
                    process.wait(timeout=8)
                except subprocess.TimeoutExpired:
                    os.killpg(process.pid, signal.SIGKILL)
                    process.wait()


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("label", help="new directory name for this capture")
    cli.add_argument("--output-root", type=Path, default=WORK,
                     help="directory for the private game copy and benchmark results")
    cli.add_argument("--build", type=lambda x: Path(x).resolve(),
                     default=PROJECT / "out/build/linux-amd64-release")
    cli.add_argument("--content", type=lambda x: Path(x).resolve(), default=ORIGINAL)
    cli.add_argument("--saves", type=lambda x: Path(x).resolve(),
                     default=ORIGINAL / "out/profile/render-timing/game/saves")
    cli.add_argument("--cache", type=lambda x: Path(x).resolve())
    cli.add_argument("--cvar", action="append", default=[], metavar="NAME=VALUE")
    cli.add_argument("--phase", action="append", default=[], metavar="LABEL:NAME=VALUE,...",
                     help="measure multiple settings in the same loaded scene")
    cli.add_argument("--warmup", type=int, default=12)
    cli.add_argument("--seconds", type=int, default=30)
    cli.add_argument("--refresh-hz", type=int, default=165, help="headless display refresh rate")
    cli.add_argument("--scene-only", action="store_true", help="verify automation without measuring FPS")
    cli.add_argument("--walk", action="store_true", help="capture a gameplay movement check after timing")
    cli.add_argument("--crowd", action="store_true",
                     help="measure while stationary before Murgo's crowd interaction")
    cli.add_argument("--crowd-route", action="store_true",
                     help="record individual guest frames while walking up to the crowd")
    args = cli.parse_args()
    if not re.fullmatch(r"[a-zA-Z0-9][a-zA-Z0-9_-]*", args.label):
        cli.error("Use a label with letters, digits, hyphens or underscores.")
    if args.seconds < 17:
        cli.error("Use at least 17 seconds for complete frame timing windows.")
    if args.refresh_hz < 1:
        cli.error("--refresh-hz must be positive.")
    if args.crowd_route:
        if args.phase or args.scene_only or args.walk:
            cli.error("--crowd-route measures one fresh approach per launch")
        args.crowd = True
        if not any(option.startswith("frame_recorder=") for option in args.cvar):
            args.cvar.append("frame_recorder=1")
    if any(not re.fullmatch(r"[a-zA-Z0-9_]+=\S+", setting) for setting in args.cvar):
        cli.error("Each cvar needs a NAME=VALUE setting.")
    phases = []
    for phase in args.phase:
        label, _, values = phase.partition(":")
        settings = values.split(",") if values else []
        if not re.fullmatch(r"[a-zA-Z0-9][a-zA-Z0-9_-]*", label) or any(
            not re.fullmatch(r"[a-zA-Z0-9_]+=\S+", setting) for setting in settings
        ):
            cli.error("Each phase needs a label and optional comma-separated NAME=VALUE settings.")
        phases.append((label, settings))
    args.phase = phases
    args.output_root.mkdir(parents=True, exist_ok=True)
    WORK.mkdir(parents=True, exist_ok=True)
    with (WORK / ".lock").open("w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        run = args.output_root.resolve() / args.label
        run.mkdir()
        run_benchmark(args, run)


if __name__ == "__main__":
    main()
