"""Build receipts must invalidate binaries when a compiled shared header changes."""

import hashlib
from pathlib import Path
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import build as host_build  # noqa: E402
import build_gui  # noqa: E402
import build_instance_package  # noqa: E402


def main():
    required = {"src/elf_identity.h", "src/pvf_encoding_table.h"}
    host = {path.relative_to(ROOT).as_posix() for path in host_build.SHARED_HEADERS}
    gui = {path.relative_to(ROOT).as_posix() for path in build_gui.SHARED_HEADERS}
    assert required <= host
    assert required <= gui

    original_root = build_instance_package.ROOT
    try:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            header = root / "src/elf_identity.h"
            header.parent.mkdir(parents=True)
            header.write_bytes(b"version one\n")
            receipt = {"src/elf_identity.h": hashlib.sha256(header.read_bytes()).hexdigest()}
            build_instance_package.ROOT = root
            required = ("src/elf_identity.h", "src/pvf_encoding_table.h")
            try:
                build_instance_package.check_sources(receipt, required)
            except ValueError as error:
                assert "src/pvf_encoding_table.h" in str(error)
            else:
                raise AssertionError("incomplete build receipt was accepted")
            encoding = root / "src/pvf_encoding_table.h"
            encoding.write_bytes(b"encoding version one\n")
            receipt["src/pvf_encoding_table.h"] = hashlib.sha256(encoding.read_bytes()).hexdigest()
            build_instance_package.check_sources(receipt, required)
            header.write_bytes(b"version two\n")
            try:
                build_instance_package.check_sources(receipt, required)
            except ValueError as error:
                assert "rebuild before packaging" in str(error)
            else:
                raise AssertionError("changed shared header was accepted by the old receipt")
    finally:
        build_instance_package.ROOT = original_root
    print("Build receipt shared-header invalidation: PASS")


if __name__ == "__main__":
    main()
