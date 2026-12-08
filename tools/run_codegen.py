"""Run ReXGlue codegen while preserving the project's checked-in CMake rules."""
from pathlib import Path
import subprocess
import sys


def main():
    scaffold = Path("generated/rexglue.cmake")
    original = scaffold.read_bytes()
    try:
        return subprocess.run(sys.argv[1:], check=False).returncode
    finally:
        if not scaffold.exists() or scaffold.read_bytes() != original:
            scaffold.write_bytes(original)


if __name__ == "__main__":
    raise SystemExit(main())
