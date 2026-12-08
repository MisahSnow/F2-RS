#!/usr/bin/env python3
"""Bake high-resolution Western Fable II GUI fonts from a local outline font."""

import argparse
from pathlib import Path
import struct

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from fontTools.ttLib import TTFont, TTLibError


FONT_NAMES = ("gui_normal.bft", "gui_small.bft", "gui_large.bft")
DEFAULT_FONT = (Path(__file__).resolve().parents[1] / "assets" / "fonts"
                / "alegreya-sans" / "AlegreyaSans-Medium.ttf")
FIRST_GLYPH = 25
GLYPH_SIZE = 22
GLYPH_COUNT = 307
LOOKUP_START = FIRST_GLYPH + GLYPH_COUNT * GLYPH_SIZE
TEXTURE_HEADER_SIZE = 88
# Use the same measurement grid for both output resolutions.
DESIGN_SCALE = 2
RASTER_SAMPLES = 4


def tiled_byte_offsets(width, height):
    """Locate the 8-byte BC4 blocks in a Xenos 2D texture."""
    x, y = np.meshgrid(np.arange(width // 4), np.arange(height // 4))
    macro = ((x >> 5) + (y >> 5) * (width // 128)) << 10
    micro = ((x & 7) + ((y & 14) << 2)) << 3
    offset = macro + ((micro & ~15) << 1) + (micro & 15) + ((y & 1) << 4)
    return (((offset & ~511) << 3) + ((y & 16) << 7) + ((offset & 448) << 2)
            + (((((y & 8) >> 2) + (x >> 3)) & 3) << 6) + (offset & 63))


def decode_atlas(data, width, height):
    lanes = np.arange(8) ^ 1  # Swap each pair of bytes to host order.
    blocks = np.frombuffer(data, dtype=np.uint8)[
        tiled_byte_offsets(width, height).reshape(-1, 1) + lanes
    ].astype(np.int32)
    high, low = blocks[:, 0], blocks[:, 1]
    palette = np.stack([
        high, low,
        *(np.where(high > low, ((7 - i) * high + i * low) // 7,
                   ((5 - i) * high + i * low) // 5) for i in range(1, 5)),
        np.where(high > low, (2 * high + 5 * low) // 7, 0),
        np.where(high > low, (high + 6 * low) // 7, 255),
    ], axis=1)
    bits = np.sum(blocks[:, 2:].astype(np.uint64) << (8 * np.arange(6, dtype=np.uint64)),
                  axis=1)
    codes = ((bits[:, None] >> (3 * np.arange(16, dtype=np.uint64))) & 7).astype(np.int32)
    pixels = np.take_along_axis(palette, codes, axis=1)
    return pixels.astype(np.uint8).reshape(height // 4, width // 4, 4, 4).transpose(
        0, 2, 1, 3).reshape(height, width)


def encode_atlas(pixels):
    height, width = pixels.shape
    blocks = pixels.reshape(height // 4, 4, width // 4, 4).transpose(
        0, 2, 1, 3).reshape(-1, 16).astype(np.int32)
    high, low = blocks.max(axis=1), blocks.min(axis=1)
    palette = np.stack([high, low, *[((7 - i) * high + i * low) // 7
                                    for i in range(1, 7)]], axis=1)
    codes = np.abs(blocks[:, :, None] - palette[:, None, :]).argmin(axis=2).astype(np.uint64)
    bits = np.sum(codes << (3 * np.arange(16, dtype=np.uint64)), axis=1)
    packed = np.column_stack([
        high, low, (bits[:, None] >> (8 * np.arange(6, dtype=np.uint64))) & 255
    ]).astype(np.uint8)
    result = np.zeros(width * height // 2, dtype=np.uint8)
    result[tiled_byte_offsets(width, height).reshape(-1, 1) + (np.arange(8) ^ 1)] = packed
    return result.tobytes()


def glyph_rectangle(data, index, width, height):
    record = FIRST_GLYPH + index * GLYPH_SIZE
    uv = struct.unpack_from(">4f", data, record)
    left, top, right, bottom = (
        round(coordinate * dimension)
        for coordinate, dimension in zip(uv, (width - 1, height - 1) * 2)
    )
    if not (0 <= left < right < width and 0 <= top < bottom < height):
        raise ValueError(f"Invalid glyph rectangle at slot {index}")
    return left, top, right, bottom


def read_layout(data):
    width = 512
    height = {89373: 256, 154909: 512}.get(len(data))
    if height is None or struct.unpack_from(">I", data)[0] != 1:
        raise ValueError("Expected an original Western Fable II GUI font")
    size = width * height // 2
    start = len(data) - size
    header = start - TEXTURE_HEADER_SIZE
    count = struct.unpack_from(">I", data, LOOKUP_START)[0]
    if (count != 0x2123 or LOOKUP_START + 4 + count * 2 != header
            or struct.unpack_from(">6I", data, header)
            != (0xFFFFFFFE, size | 4, 0, 2, width, height)
            or struct.unpack_from(">I", data, start - 4)[0] != size):
        raise ValueError("Unexpected Western font character map or texture header")
    slots = {}
    for codepoint, (index,) in enumerate(struct.iter_unpack(">H", data[LOOKUP_START + 4:header])):
        if index < GLYPH_COUNT:
            slots[index] = (bytes([codepoint]).decode("cp1252")
                            if 0x80 <= codepoint <= 0x9F else chr(codepoint))
    if len(slots) != GLYPH_COUNT:
        raise ValueError("Incomplete Western font character map")
    return width, height, start, header, slots


def draw_glyph(font, letter, row_height, baseline, atlas_scale):
    left, top, right, bottom = font.getbbox(letter, anchor="ls")
    if right <= left or bottom <= top:
        return None
    mask = Image.new("L", (right - left, bottom - top))
    ImageDraw.Draw(mask).text((-left, -top), letter, font=font, anchor="ls", fill=255)
    ink = mask.getbbox()
    if not ink:
        return None
    design_pixel = RASTER_SAMPLES * DESIGN_SCALE
    ink_left, ink_right = left + ink[0], left + ink[2]
    bearing = ink_left // design_pixel
    width = (ink_right + design_pixel - 1) // design_pixel - bearing
    advance = max(1, round(font.getlength(letter) / design_pixel))
    canvas = Image.new("L", (width * design_pixel, row_height * RASTER_SAMPLES))
    offset_y = baseline * RASTER_SAMPLES + top + ink[1]
    if offset_y < 0 or offset_y + ink[3] - ink[1] > canvas.height:
        raise ValueError(f"Glyph {letter!r} exceeds the font row")
    canvas.paste(mask.crop(ink), (ink_left - bearing * design_pixel, offset_y))
    atlas_height = row_height * atlas_scale // DESIGN_SCALE
    return canvas.resize((width * atlas_scale, atlas_height), Image.Resampling.LANCZOS), (
        bearing, width, advance)


def bake(data, font_path, cmap, atlas_scale=4):
    width, height, start, header, slots = read_layout(data)
    original = Image.fromarray(decode_atlas(data[start:], width, height))
    cap_rectangle = glyph_rectangle(data, ord("H") - 32, width, height)
    capital = original.crop(cap_rectangle).getbbox()
    if capital is None or ord("H") not in cmap:
        raise ValueError("The original and replacement fonts both need a capital H")
    row_height = (cap_rectangle[3] - cap_rectangle[1]) * DESIGN_SCALE
    probe = ImageFont.truetype(str(font_path), size=200)
    cap_pixels = -probe.getbbox("H", anchor="ls")[1]
    if cap_pixels <= 0:
        raise ValueError("Replacement font has an invalid cap height")
    letters = [letter for letter in slots.values() if ord(letter) in cmap and letter.strip()]
    font_size = round((capital[3] - capital[1]) * DESIGN_SCALE * RASTER_SAMPLES * 200 / cap_pixels)
    # Fit a representative line with one point size so longer labels stay near
    # their original layout without changing individual letter proportions.
    sample = "The quick brown fox jumps over the lazy dog."
    sample_letters = [letter for letter in sample if ord(letter) in cmap]
    if sample_letters:
        original_advance = sum(struct.unpack_from(
            ">h", data, FIRST_GLYPH + (ord(letter) - 32) * GLYPH_SIZE + 20)[0]
            for letter in sample_letters)
        sample_at_probe_size = sum(probe.getlength(letter) for letter in sample_letters)
        if sample_at_probe_size > 0:
            fit_size = round(original_advance * DESIGN_SCALE * RASTER_SAMPLES * 200 / sample_at_probe_size)
            font_size = min(font_size, fit_size)
    while font_size > 0:
        font = ImageFont.truetype(str(font_path), size=font_size)
        bounds = [font.getbbox(letter, anchor="ls") for letter in letters]
        first_baseline = max((-top + RASTER_SAMPLES - 1) // RASTER_SAMPLES for _, top, _, _ in bounds)
        last_baseline = row_height - max((bottom + RASTER_SAMPLES - 1) // RASTER_SAMPLES
                                         for _, _, _, bottom in bounds)
        if first_baseline <= last_baseline:
            break
        font_size -= 1
    if font_size <= 0:
        raise ValueError("The replacement font does not fit the original line height")
    baseline = max(first_baseline, min(last_baseline, capital[3] * DESIGN_SCALE))
    atlas = Image.new("L", (width * atlas_scale, height * atlas_scale))
    glyph_height = row_height * atlas_scale // DESIGN_SCALE
    prefix = bytearray(data[:start])
    replacements = 0
    rectangles = {}
    gutter = atlas_scale
    column = row = gutter
    for index, letter in slots.items():
        old = glyph_rectangle(data, index, width, height)
        source = original.crop(old)
        replacement = (draw_glyph(font, letter, row_height, baseline, atlas_scale)
                       if source.getbbox() and ord(letter) in cmap and letter != "\u00ad" else None)
        record = FIRST_GLYPH + index * GLYPH_SIZE
        if replacement is None:
            glyph = source.resize((source.width * atlas_scale, glyph_height), Image.Resampling.BILINEAR)
        else:
            glyph, metrics = replacement
            struct.pack_into(">3h", prefix, record + 16, *metrics)
            replacements += 1
        if column + glyph.width + gutter >= atlas.width:
            column = gutter
            row += glyph_height + gutter * 2
        if row + glyph_height + gutter >= atlas.height:
            if atlas.height == atlas.width:
                raise ValueError(f"The replacement glyphs do not fit the {atlas.width}×{atlas.height} atlas")
            expanded = Image.new("L", (atlas.width, atlas.width))
            expanded.paste(atlas, (0, 0))
            atlas = expanded
        atlas.paste(glyph, (column, row))
        rectangles[index] = (column, row, column + glyph.width, row + glyph_height)
        column += glyph.width + gutter * 2

    for index, (left, top, right, bottom) in rectangles.items():
        record = FIRST_GLYPH + index * GLYPH_SIZE
        struct.pack_into(">4f", prefix, record, left / (atlas.width - 1), top / (atlas.height - 1),
                         right / (atlas.width - 1), bottom / (atlas.height - 1))

    size = atlas.width * atlas.height // 2
    struct.pack_into(">I", prefix, header + 4, size | 4)
    struct.pack_into(">II", prefix, header + 16, *atlas.size)
    struct.pack_into(">I", prefix, start - 4, size)
    return prefix + encode_atlas(np.asarray(atlas)), replacements, atlas.size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path, help="Original data/language/en-uk/fonts directory")
    parser.add_argument("output", type=Path, help="New directory for the three generated BFT files")
    parser.add_argument("--font", type=Path, default=DEFAULT_FONT, help="Local TTF or OTF file")
    parser.add_argument("--atlas-scale", type=int, choices=(2, 4), default=4,
                        help="Atlas resolution relative to the original (default: 4)")
    args = parser.parse_args()
    try:
        with TTFont(args.font) as font:
            cmap = font.getBestCmap() or {}
        # Generate and validate all three before creating any output files.
        results = [(name, bake((args.original / name).read_bytes(), args.font, cmap, args.atlas_scale))
                   for name in FONT_NAMES]
        args.output.mkdir(parents=True)
        for name, (data, replaced, (width, height)) in results:
            (args.output / name).write_bytes(data)
            print(f"{name}: {width}x{height}, {replaced} glyphs rasterized from {args.font.name}")
    except (OSError, ValueError, TTLibError, struct.error) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
