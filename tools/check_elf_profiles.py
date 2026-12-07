#!/usr/bin/env python3
"""Check resources/elf-profiles.ini against src/elf_identity.h.

The profiles file is the declarative registry of "which fixed binary is this and
which capabilities may it enable". The C header is what the runtime actually
compiles in. They must agree exactly: a hash added to one side and not the other
would either be accepted at load time without a declared capability, or declared
but never reachable.

Exit code 0 when both sides agree, 1 otherwise.

Standard library only.
"""
from __future__ import annotations

import argparse
import configparser
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROFILES = ROOT / "resources" / "elf-profiles.ini"
HEADER = ROOT / "src" / "elf_identity.h"
SHA256 = re.compile(r"^[0-9a-f]{64}$")
REQUIRED = ("sha256", "role", "capabilities", "header")


def header_macros(text: str) -> dict[str, str]:
    return dict(re.findall(r"#define\s+(\w+)\s+\"([0-9a-f]{64})\"", text))


def load_profiles(path: Path) -> configparser.ConfigParser:
    parser = configparser.ConfigParser(interpolation=None)
    with path.open(encoding="utf-8") as stream:
        parser.read_file(stream)
    return parser


def problems(profiles: configparser.ConfigParser, macros: dict[str, str]) -> list[str]:
    found = []
    if not profiles.sections():
        return ["elf-profiles.ini has no sections"]
    seen_hashes = set()
    for name in profiles.sections():
        values = profiles[name]
        missing = [key for key in REQUIRED if not values.get(key, "").strip()]
        if missing:
            found.append(f"[{name}] missing: {', '.join(missing)}")
            continue
        digest = values["sha256"].strip()
        if not SHA256.fullmatch(digest):
            found.append(f"[{name}] sha256 is not 64 lowercase hex characters")
        if digest in seen_hashes:
            found.append(f"[{name}] duplicates another profile's sha256")
        seen_hashes.add(digest)
        macro = values["header"].strip()
        if macro not in macros:
            found.append(f"[{name}] header macro {macro} is not defined in elf_identity.h")
        elif macros[macro] != digest:
            found.append(
                f"[{name}] sha256 does not match {macro} in elf_identity.h"
            )
    covered = {profiles[name]["sha256"].strip() for name in profiles.sections()
               if profiles[name].get("sha256")}
    uncovered = [macro for macro, digest in macros.items() if digest not in covered]
    if uncovered:
        found.append("no profile for header macro(s): " + ", ".join(sorted(uncovered)))
    return found


def selftest() -> int:
    """Exercise the comparison on synthetic data; no repository files needed."""
    def parse(text):
        parser = configparser.ConfigParser(interpolation=None)
        parser.read_string(text)
        return parser

    good = parse("[one]\nsha256=" + "a" * 64 + "\nrole=r\ncapabilities=c\nheader=M\n")
    cases = [
        ("matching pair", problems(good, {"M": "a" * 64}), True),
        ("hash differs", problems(good, {"M": "b" * 64}), False),
        ("macro missing", problems(good, {}), False),
        ("profile missing field",
         problems(parse("[one]\nsha256=" + "a" * 64 + "\n"), {"M": "a" * 64}), False),
        ("unused header hash",
         problems(good, {"M": "a" * 64, "OTHER": "c" * 64}), False),
    ]
    failures = 0
    for label, found, ok in cases:
        if bool(found) == ok:
            failures += 1
            print(f"FAIL {label}: unexpected result {found}")
    print(f"elf profile selftest: {len(cases)} cases, {failures} failures")
    return 1 if failures else 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--profiles", type=Path, default=PROFILES)
    parser.add_argument("--header", type=Path, default=HEADER)
    parser.add_argument("--selftest", action="store_true")
    args = parser.parse_args()
    if args.selftest:
        return selftest()

    profiles = load_profiles(args.profiles)
    macros = header_macros(args.header.read_text(encoding="utf-8"))
    found = problems(profiles, macros)
    for message in found:
        print(f"error: {message}")
    print(f"elf profiles: {len(profiles.sections())} profiles, "
          f"{len(macros)} header macros, {len(found)} problems -> "
          + ("FAILED" if found else "ok"))
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
