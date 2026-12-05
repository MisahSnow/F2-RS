"""A stopped game may leave one incomplete final cache record."""

from pathlib import Path
import runpy
import struct
import zlib

import pytest

catalog = runpy.run_path(str(Path(__file__).resolve().parents[2] / "tools/build_shader_catalog.py"))


def checksum(data, size):
    return zlib.crc32(data[:size])


def test_partial_final_shader_preserves_complete_records():
    code = bytes(range(12))
    key = checksum(code, len(code))
    record = struct.pack("<QI", key, 3) + code
    data = catalog["SHADER_HEADER"] + record + record[:-4]
    with pytest.warns(UserWarning, match="incomplete final shader"):
        assert list(catalog["read_shaders"](data, checksum)) == [(key, record)]


def test_complete_shader_with_bad_checksum_fails():
    data = catalog["SHADER_HEADER"] + struct.pack("<QI", 0, 3) + bytes(12)
    with pytest.raises(ValueError, match="invalid shader"):
        list(catalog["read_shaders"](data, checksum))


def test_partial_final_pipeline_preserves_complete_records():
    description = bytes(58)
    record = struct.pack("<Q", checksum(description, len(description))) + description
    data = catalog["PIPELINE_HEADER"] + record + record[:15]
    with pytest.warns(UserWarning, match="incomplete final pipeline"):
        assert list(catalog["read_pipelines"](data, checksum)) == [record]
