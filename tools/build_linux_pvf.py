"""Build the optional Linux i386 PVF compatibility preload with Zig.

This is separate from the Windows package and introduces no WSL dependency.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess

from bootstrap import ROOT, BUILD, external_output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=shutil.which("zig"), help="Zig executable")
    parser.add_argument("--output", type=Path, default=BUILD / "linux-pvf")
    args = parser.parse_args()
    if not args.cc:
        parser.error("provide --cc pointing to a Zig compiler")
    output = external_output(args.output)
    output.mkdir(parents=True, exist_ok=True)
    source = ROOT / "src/linux/pvf.c"
    module = output / "dnf-pvf-i386.so"
    command = [str(args.cc), "cc", "-target", "x86-linux-gnu.2.17", "-std=c11",
               "-Wall", "-Wextra", "-Werror", "-O2", "-shared", "-fPIC",
               "-fvisibility=hidden", str(source), "-o", str(module)]
    temporary = BUILD / "linux-pvf-tmp"
    temporary.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, TMP=str(temporary), TEMP=str(temporary), TMPDIR=str(temporary),
               ZIG_LOCAL_CACHE_DIR=str(BUILD / ".zig-local-cache"),
               ZIG_GLOBAL_CACHE_DIR=str(BUILD / ".zig-global-cache"))
    subprocess.run(command, cwd=ROOT, env=env, check=True)
    record = {"command": command, "compiler_version": subprocess.check_output([args.cc, "version"], text=True).strip(),
              "target": "Linux i386, glibc >= 2.17", "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
              "output_sha256": hashlib.sha256(module.read_bytes()).hexdigest(),
              "activation": "DNF_NATIVE_SCRIPT_ENCODING=GBK|BIG5 LD_PRELOAD=<absolute-module-path>[:existing-preloads] <original-game> <arguments>",
              "revert": "stop game, remove module from LD_PRELOAD; original ELF and PVF are never written"}
    (output / "build-receipt.json").write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
    print(module)


if __name__ == "__main__":
    main()
