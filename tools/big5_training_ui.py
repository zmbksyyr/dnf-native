"""Guard the optional training-room UI callback in the bundled BIG5 PVF."""

import argparse
import hashlib
import mmap
import re
import struct
import zlib
from pathlib import Path

from bootstrap import external_output


ORIGINAL_SHA256 = "c3dde22a8b19e5deff5c498533e0830d13fec5605e81adeda9373841e6e22dec"
FIXED_SHA256 = "4827c2df105878c0c34982ab01f26a7352de741fc48a6df6bf814846ae0c2b63"
SCRIPT = b"sqr/blood/blood_common.nut"
SCRIPT_SHA256 = "a7631b41cde8e3572677ae601938804c6b2d258bac365c8b1e4af5ec872ff636"


def crypt_block(data, checksum, *, encrypt=False):
    output = bytearray(len(data))
    mask = checksum ^ 0x81A79011
    for index, (word,) in enumerate(struct.iter_unpack("<I", data)):
        if encrypt:
            value = (((word << 6) | (word >> 26)) & 0xFFFFFFFF) ^ mask
        else:
            word ^= mask
            value = ((word >> 6) | (word << 26)) & 0xFFFFFFFF
        struct.pack_into("<I", output, 4 * index, value)
    return output


def guard_training_ui(raw):
    if hashlib.sha256(raw).hexdigest() != ORIGINAL_SHA256:
        raise ValueError("Training UI fix requires the bundled BIG5 PVF")

    header = 4 + struct.unpack_from("<I", raw)[0]
    _, tree_size, tree_checksum, count = struct.unpack_from("<4I", raw, header)
    tree_start = header + 16
    tree_end = tree_start + tree_size
    tree = crypt_block(raw[tree_start:tree_end], tree_checksum)
    if zlib.crc32(tree, count) != tree_checksum:
        raise ValueError("Invalid PVF tree checksum")

    position = 0
    for _ in range(count):
        name_seed, name_length = struct.unpack_from("<2I", tree, position)
        name_start = position + 8
        name_end = name_start + name_length
        name = tree[name_start:name_end].lower().replace(b"\\", b"/")
        position = name_end + 12
        if name == SCRIPT:
            break
    else:
        raise ValueError("Blood display script is absent from the bundled PVF")

    length, checksum, relative_offset = struct.unpack_from("<3I", tree, name_end)
    start = tree_end + relative_offset
    end = start + length
    script = crypt_block(raw[start:end], checksum)
    if hashlib.sha256(script).hexdigest() != SCRIPT_SHA256 or zlib.crc32(script, name_seed) != checksum:
        raise ValueError("Unexpected blood display script in the bundled PVF")

    callback = script.index(b"function drawCustomUI_Swordman")
    call = script.index(b"drawTrainingroomMainUi(obj );", callback)
    guard = b'if ("drawTrainingroomMainUi" in getroottable()) '
    updated = script[:call] + guard + script[call:]
    # Reuse blank lines to keep the PVF entry's original size and offset.
    updated = re.sub(rb"(?m)^[ \t]*\r?\n", b"", updated)
    if len(updated) > length:
        raise ValueError("Guarded blood display script exceeds its original size")
    updated = updated.ljust(length, b" ")
    new_checksum = zlib.crc32(updated, name_seed)
    struct.pack_into("<I", tree, name_end + 4, new_checksum)
    new_tree_checksum = zlib.crc32(tree, count)

    result = bytearray(raw)
    struct.pack_into("<I", result, header + 8, new_tree_checksum)
    result[tree_start:tree_end] = crypt_block(tree, new_tree_checksum, encrypt=True)
    result[start:end] = crypt_block(updated, new_checksum, encrypt=True)
    if hashlib.sha256(result).hexdigest() != FIXED_SHA256:
        raise ValueError("Guarded PVF does not match the verified BIG5 revision")
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    output = external_output(args.output)
    with args.source.open("rb") as stream, mmap.mmap(stream.fileno(), 0, access=mmap.ACCESS_READ) as raw:
        fixed = guard_training_ui(raw)
    with output.open("xb") as stream:
        stream.write(fixed)
    print(hashlib.sha256(fixed).hexdigest(), output)


if __name__ == "__main__":
    main()
