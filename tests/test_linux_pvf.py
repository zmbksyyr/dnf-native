"""Run the shipped Linux preload against real original-ELF functions.

Build linux_pvf.c as an i386 glibc-2.17 shared fixture with -fPIC -ldl first.
Both PVFs must be tested separately; this test does not start the whole server.
"""
import argparse
import datetime
import hashlib
import json
import os
from pathlib import Path
import resource
import shutil
import subprocess
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from bootstrap import BUILD, external_output

GAME_HASH = "da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979"


def digest(path):
    value = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            value.update(block)
    return value.hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", required=True, type=Path)
    parser.add_argument("--pvf", required=True, type=Path)
    parser.add_argument("--encoding", required=True, choices=("GBK", "BIG5"))
    parser.add_argument("--module", required=True, type=Path)
    parser.add_argument("--fixture", required=True, type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    for name in ("game", "pvf", "module", "fixture"):
        setattr(args, name, getattr(args, name).resolve(strict=True))
    assert digest(args.game) == GAME_HASH
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    work = external_output(args.output or BUILD / "probes" / stamp / "linux-pvf")
    work.mkdir(parents=True, exist_ok=False)
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    sources = {str(path): digest(path) for path in (args.game, args.pvf, args.module, args.fixture)}
    pvf = work / "Script.pvf"
    shutil.copyfile(args.pvf, pvf)
    env = dict(os.environ, DNF_NATIVE_SCRIPT_ENCODING=args.encoding, DNF_PVF_PROBE_FIXTURE="1",
               LD_PRELOAD=str(args.module) + ":" + str(args.fixture))
    for key in ("DNF_NATIVE_PVF_TEST_BAD_BYTES", "DNF_NATIVE_PVF_TEST_DENY_PROTECT"):
        env.pop(key, None)
    record = {"utc": datetime.datetime.now(datetime.timezone.utc).isoformat(), "scope": __doc__,
              "sources": sources, "encoding": args.encoding, "cases": []}

    def run(label, case, expected, settings=None, executable=None, required=b"", installed=True):
        current = dict(env)
        for key, value in (settings or {}).items():
            if value is None:
                current.pop(key, None)
            else:
                current[key] = value
        cwd = work / label
        cwd.mkdir()
        command = [str(executable or args.game), str(pvf), case]
        started = time.monotonic()
        result = subprocess.run(command, cwd=cwd, env=current, capture_output=True, timeout=60)
        (cwd / "stdout.log").write_bytes(result.stdout)
        (cwd / "stderr.log").write_bytes(result.stderr)
        passed = result.returncode == expected and required in result.stdout + result.stderr
        passed &= (b"scope=execution-memory" in result.stderr) == installed
        if case == "mixed" and expected == 42:
            passed &= result.stdout.count(b"metadata=preserved") == 36
        row = {"case": label, "command": command, "expected_exit": expected, "exit_code": result.returncode,
               "seconds": time.monotonic() - started, "passed": bool(passed),
               "stdout": str(cwd / "stdout.log"), "stderr": str(cwd / "stderr.log")}
        record["cases"].append(row)
        (work / "receipt.json").write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(row), flush=True)
        assert passed, "See retained logs: " + str(cwd)

    run("encoding", "encoding-" + args.encoding, 42,
        required=("original-loader script=" + args.encoding).encode())
    run("mixed", "mixed", 42)
    run("present-default", "present-default", 42, required=b"present-default layer=")
    for case in ("missing-layer", "negative-layer", "invalid-job", "invalid-type"):
        run(case, case, 126, required=b"missing layout required to supply layer or unsupported animation mode")
    run("missing-encoding", "encoding-" + args.encoding, 126,
        {"DNF_NATIVE_SCRIPT_ENCODING": None}, required=b"must explicitly select GBK or BIG5", installed=False)
    run("invalid-encoding", "encoding-" + args.encoding, 126,
        {"DNF_NATIVE_SCRIPT_ENCODING": "UTF8"}, required=b"must explicitly select GBK or BIG5", installed=False)
    run("changed-memory", "encoding-" + args.encoding, 126,
        {"DNF_NATIVE_PVF_TEST_BAD_BYTES": "1"}, required=b"original addresses/bytes differ", installed=False)
    run("denied-write", "encoding-" + args.encoding, 126,
        {"DNF_NATIVE_PVF_TEST_DENY_PROTECT": "3"}, required=b"cannot make PVF correction writable", installed=False)
    run("denied-restore", "encoding-" + args.encoding, 126,
        {"DNF_NATIVE_PVF_TEST_DENY_PROTECT": "6"}, required=b"cannot restore PVF correction text protection")
    changed = work / "changed-game"
    shutil.copyfile(args.game, changed)
    # Change a byte in the non-loaded symbol-name table, preserving execution.
    import struct
    with changed.open("r+b") as file:
        header = file.read(52)
        shoff = struct.unpack_from("<I", header, 32)[0]
        shsize, shcount, names_index = struct.unpack_from("<HHH", header, 46)
        assert names_index < shcount
        file.seek(shoff + names_index * shsize)
        section = file.read(shsize)
        offset, length = struct.unpack_from("<II", section, 16)
        assert length > 2
        file.seek(offset + 1)
        original = file.read(1)
        file.seek(offset + 1)
        file.write(bytes([original[0] ^ 1]))
    changed.chmod(0o755)
    run("changed-file", "encoding-" + args.encoding, 126, executable=changed,
        required=b"unsupported running ELF SHA-256", installed=False)
    record["source_unchanged"] = all(digest(Path(path)) == value for path, value in sources.items())
    record["passed"] = record["source_unchanged"] and all(row["passed"] for row in record["cases"])
    (work / "receipt.json").write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
    assert record["passed"]
    print("Linux PVF receipt:", work / "receipt.json", flush=True)


if __name__ == "__main__":
    main()
