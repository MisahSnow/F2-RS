"""Build Fable II's Linux warmup catalog from local cache/shaders/shareable directories."""

import argparse
import ctypes
import ctypes.util
import os
from pathlib import Path
import struct
import tempfile
import warnings

TITLE = "4D5307F1"
SHADERS = TITLE + ".xsh"
PIPELINES = TITLE + ".fbo.vk.xpso"
SHADER_HEADER = b"XESH" + bytes.fromhex("20201219")
PIPELINE_HEADER = b"XEPS" + bytes(4) + bytes.fromhex("20260228")
SHADER_RECORD = struct.Struct("<QI")
PIPELINE_RECORD_SIZE = 66


def read_shaders(data, hash64, *, source="shader storage"):
    if not data.startswith(SHADER_HEADER):
        raise ValueError("incompatible Xenos shader header")
    offset = len(SHADER_HEADER)
    while offset < len(data):
        if len(data) - offset < SHADER_RECORD.size:
            warnings.warn(f"{source}: ignoring an incomplete final shader header")
            break
        key, typed_count = SHADER_RECORD.unpack_from(data, offset)
        count = typed_count & 0x7fffffff
        start = offset + SHADER_RECORD.size
        end = start + count * 4
        if end > len(data) and 0 < count <= 0xffff:
            warnings.warn(f"{source}: ignoring an incomplete final shader")
            break
        if not 0 < count <= 0xffff or hash64(data[start:end], end - start) != key:
            raise ValueError(f"invalid shader at byte {offset}")
        yield key, data[offset:end]
        offset = end


def read_pipelines(data, hash64, *, source="pipeline storage"):
    if not data.startswith(PIPELINE_HEADER):
        raise ValueError("incompatible Vulkan pipeline header")
    for offset in range(len(PIPELINE_HEADER), len(data), PIPELINE_RECORD_SIZE):
        record = data[offset:offset + PIPELINE_RECORD_SIZE]
        if len(record) != PIPELINE_RECORD_SIZE:
            warnings.warn(f"{source}: ignoring an incomplete final pipeline")
            break
        if hash64(record[8:], len(record) - 8) != int.from_bytes(record[:8], "little"):
            raise ValueError(f"invalid pipeline at byte {offset}")
        yield record


def write_atomic(path, data):
    fd, tmp_name = tempfile.mkstemp(dir=path.parent)
    tmp = Path(tmp_name)
    try:
        with os.fdopen(fd, "wb") as file:
            file.write(data)
            file.flush()
            os.fsync(file.fileno())
        tmp.chmod(0o644)
        tmp.replace(path)
    finally:
        tmp.unlink(missing_ok=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directories", nargs="+", type=Path)
    parser.add_argument("-o", "--output", required=True, type=Path, help="game assets/shader-warmup directory")
    args = parser.parse_args()
    library = ctypes.util.find_library("xxhash")
    if not library:
        parser.error("libxxhash is required to validate the renderer's checksums")
    hash64 = ctypes.CDLL(library).XXH3_64bits
    hash64.argtypes = [ctypes.c_char_p, ctypes.c_size_t]
    hash64.restype = ctypes.c_uint64
    shaders = {}
    pipelines = set()
    bank_checksums = set()
    directories = list(args.directories)
    if (args.output / PIPELINES).exists():
        directories.append(args.output)
    for directory in dict.fromkeys(directories):
        try:
            bank = directory / (TITLE + ".bank.xsh")
            if bank.is_file():
                data = bank.read_bytes()
                if len(data) < 32 or data[:8] != b"FSBK\x02\x00\x00\x00":
                    raise ValueError("invalid shader bank index header")
                checksum = struct.unpack_from("<Q", data, 24)[0]
                if checksum not in bank_checksums:
                    if hash64(data[32:], len(data) - 32) != checksum:
                        raise ValueError("invalid shader bank index checksum")
                    shaders.update(read_shaders(SHADER_HEADER + data[32:], hash64, source=bank))
                    bank_checksums.add(checksum)
            for key, record in read_shaders((directory / SHADERS).read_bytes(), hash64, source=directory):
                if shaders.setdefault(key, record) != record:
                    raise ValueError("conflicting shader programs with the same hash")
            pipelines.update(read_pipelines((directory / PIPELINES).read_bytes(), hash64, source=directory))
        except (OSError, ValueError, struct.error) as exc:
            parser.error(f"{directory}: {exc}")

    needed = set()
    for record in pipelines:
        for offset, pixel in [(8, False), (24, True)]:
            key = struct.unpack_from("<Q", record, offset)[0]
            if pixel and not key:
                continue
            if key not in shaders or (SHADER_RECORD.unpack_from(shaders[key])[1] >> 31) != pixel:
                parser.error(f"missing matching shader {key:016x} for a recorded pipeline")
            needed.add(key)
    if not pipelines:
        parser.error("no recorded pipelines in the supplied directories")
    args.output.mkdir(parents=True, exist_ok=True)
    write_atomic(args.output / SHADERS, SHADER_HEADER + b"".join(shaders[h] for h in sorted(needed)))
    write_atomic(args.output / PIPELINES, PIPELINE_HEADER + b"".join(sorted(pipelines)))
    print(f"Saved {len(pipelines)} pipeline recipes and {len(needed)} referenced shaders in {args.output}")


if __name__ == "__main__":
    main()
