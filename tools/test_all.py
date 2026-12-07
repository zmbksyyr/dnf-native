#!/usr/bin/env python3
"""One entry point for the dnf-native test suite.

The suite is a set of standalone scripts with different prerequisites. This
runner makes those prerequisites explicit instead of silently failing:

* ``build``   - needs ``tools/bootstrap.py`` + ``tools/build_all.py``
* ``host``    - build, plus the host binaries (defaults to the build dir)
* ``gui``     - a packaged GUI exe and each script's declared prerequisites
* ``package`` - a packaged release directory
* ``db``      - needs explicitly supplied real database/client prerequisites

Every test that accepts a forwarded option (``--gui``, ``--instance``, ...)
gets it only when the option is supplied, so a missing prerequisite becomes a
SKIP with an explicit reason rather than a stack trace.

Exit codes: 0 all selected tests passed (skips allowed), 1 any failure,
2 bad usage. ``--list`` always exits 0.

Standard library only.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TESTS_DIR = ROOT / "tests"

# name -> (group, options accepted by that script)
TEST_SPECS: dict[str, tuple[str, list[str]]] = {
    "test_auction_catalog.py": ("db", ["expect-hash", "expect-item", "gui-build", "output", "pvf", "reference-zip"]),
    "test_auction_guard.py": ("build", []),
    "test_auction_runtime.py": ("build", []),
    "test_bridge.py": ("db", ["client", "db-config", "game-proxy", "host", "port"]),
    "test_build_receipts.py": ("build", []),
    "test_channel.py": ("host", ["host", "port"]),
    "test_clone_parallel.py": ("host", ["hosts", "label", "linux-distro"]),
    "test_descriptors.py": ("host", ["hosts"]),
    "test_diagnostics.py": ("build", []),
    "test_elf.py": ("build", []),
    "test_entry.py": ("build", []),
    "test_epoll.py": ("host", ["hosts"]),
    "test_file_sync.py": ("host", ["hosts"]),
    "test_files.py": ("build", ["build-only"]),
    "test_frida.py": ("build", ["item-reset"]),
    "test_frida_reload.py": ("host", ["host"]),
    "test_futex.py": ("host", ["hosts", "robust"]),
    "test_game_compat.py": ("build", []),
    "test_game_rules.py": ("build", ["level", "work"]),
    "test_gui_auction.py": ("gui", ["gui", "instance"]),
    "test_gui_client.py": ("gui", ["check-big5-repair", "client", "gui", "source-instance"]),
    "test_gui_gameplay.py": ("gui", ["gui", "instance"]),
    "test_gui_interactions.py": ("gui", ["gui", "instance"]),
    "test_gui_keyboard.py": ("gui", ["gui", "instance"]),
    "test_gui_layout.py": ("gui", ["gui", "instance"]),
    "test_gui_logs.py": ("gui", ["gui", "instance"]),
    "test_gui_long_path.py": ("gui", ["gui"]),
    "test_gui_maintenance.py": ("gui", ["gui", "instance"]),
    "test_gui_metrics.py": ("gui", ["gui", "instance"]),
    "test_gui_metrics_sample.py": ("build", ["gui-build-dir", "pid"]),
    "test_gui_plugins.py": ("gui", ["gui", "hosts", "nosegneg", "source-instance", "timeout"]),
    "test_gui_readiness.py": ("gui", ["gui", "instance", "pvf", "script-encoding"]),
    "test_gui_robot.py": ("gui", ["gui", "instance"]),
    "test_gui_services.py": ("gui", ["gui", "instance"]),
    "test_instance_workflow.py": ("gui", ["gui", "pvf"]),
    "test_ipc.py": ("build", []),
    "test_ld.py": ("build", []),
    "test_linux_pvf.py": ("db", ["encoding", "fixture", "game", "module", "output", "pvf"]),
    "test_login.py": ("db", ["instance-source", "launcher", "port"]),
    "test_luv.py": ("host", ["host"]),
    "test_madvise.py": ("build", []),
    "test_mysql_maintenance.py": ("db", ["database-source", "exe"]),
    "test_mysql_tools.py": ("db", ["exe"]),
    "test_net.py": ("host", ["hosts"]),
    "test_net_buffered.py": ("host", ["buffered-reset", "case", "hosts", "linux-distro", "native", "port", "probe-limits"]),
    "test_net_closed.py": ("host", ["buffered-reset", "case", "hosts", "linux-distro", "native", "signal"]),
    "test_net_nowait.py": ("host", ["case", "hosts", "linux-distro", "native", "port"]),
    "test_poll.py": ("host", ["hosts"]),
    "test_process_signal.py": ("build", []),
    "test_pvf_templates.py": ("db", ["expect-encoding", "pvf"]),
    "test_relay.py": ("host", ["concurrent-clients", "host", "load-seconds", "reconnect-rounds"]),
    "test_resource_encodings.py": ("package", ["package"]),
    "test_select_close.py": ("host", ["hosts"]),
    "test_service_shutdown.py": ("gui", ["gui", "instance"]),
    "test_shared_entry.py": ("host", ["hosts"]),
    "test_site_cache.py": ("build", []),
    "test_sysinfo.py": ("build", []),
    "test_tcp_disconnect.py": ("host", ["hosts"]),
    "test_timezone.py": ("host", ["hosts", "output"]),
    "test_tls.py": ("build", []),
    "test_vm.py": ("build", []),
    "test_vm_concurrent.py": ("host", ["hosts"]),
    "test_zero_pages.py": ("build", []),
}

FLAG_OPTIONS = {
    ("test_bridge.py", "game-proxy"),
    ("test_files.py", "build-only"),
    ("test_frida.py", "item-reset"),
    ("test_futex.py", "robust"),
    ("test_gui_client.py", "check-big5-repair"),
    ("test_gui_plugins.py", "nosegneg"),
    ("test_net_buffered.py", "buffered-reset"),
    ("test_net_buffered.py", "probe-limits"),
    ("test_net_closed.py", "buffered-reset"),
}
REPEATABLE_OPTIONS = {
    ("test_auction_catalog.py", "expect-hash"),
    ("test_auction_catalog.py", "expect-item"),
    ("test_auction_catalog.py", "pvf"),
}
TESTS: dict[str, tuple[str, dict[str, str]]] = {
    name: (group, {option: ("flag" if (name, option) in FLAG_OPTIONS else "value")
                   for option in options})
    for name, (group, options) in TEST_SPECS.items()
}

REQUIRED: dict[str, list[str]] = {
    "test_auction_catalog.py": ['gui-build', 'reference-zip', 'pvf', 'output'],
    "test_bridge.py": ['db-config'],
    "test_gui_auction.py": ['instance', 'gui'],
    "test_gui_client.py": ['gui', 'source-instance', 'client'],
    "test_gui_gameplay.py": ['instance', 'gui'],
    "test_gui_interactions.py": ['gui', 'instance'],
    "test_gui_keyboard.py": ['gui', 'instance'],
    "test_gui_layout.py": ['gui', 'instance'],
    "test_gui_logs.py": ['instance', 'gui'],
    "test_gui_long_path.py": ['gui'],
    "test_gui_maintenance.py": ['instance', 'gui'],
    "test_gui_metrics.py": ['gui', 'instance'],
    "test_gui_metrics_sample.py": ['gui-build-dir'],
    "test_gui_plugins.py": ['source-instance'],
    "test_gui_readiness.py": ['instance', 'gui'],
    "test_gui_robot.py": ['gui', 'instance'],
    "test_gui_services.py": ['instance'],
    "test_instance_workflow.py": ['gui', 'pvf'],
    "test_linux_pvf.py": ['game', 'pvf', 'encoding', 'module', 'fixture'],
    "test_mysql_maintenance.py": ['exe', 'database-source'],
    "test_resource_encodings.py": ['package'],
    "test_service_shutdown.py": ['instance', 'gui'],
    "test_timezone.py": ['output'],
}

GROUPS = ("build", "host", "gui", "package", "db")
AUTO_GROUPS = ("build", "host")
LOOSE_HOST_GROUPS = ("build", "host")
DEFAULT_GUI_TESTS = {"test_gui_plugins.py", "test_gui_services.py"}


def _build_paths() -> tuple[Path, Path]:
    """Import the pinned output layout without running bootstrap."""
    sys.path.insert(0, str(ROOT / "tools"))
    import bootstrap  # noqa: PLC0415 - intentional lazy import

    return bootstrap.BUILD, bootstrap.TOOLCHAIN


def build_argv(name: str, options: dict[str, str | list[str]]) -> list[str]:
    """Command line for one test, forwarding only the options it accepts."""
    accepted = TESTS[name][1]
    argv = [sys.executable, "-B", str(TESTS_DIR / name)]
    for key, value in options.items():
        if key in accepted:
            if accepted[key] == "flag":
                if not isinstance(value, str):
                    raise ValueError(f"--{key} is not repeatable")
                enabled = parse_flag(value)
                if enabled:
                    argv.append(f"--{key}")
            else:
                values = value if isinstance(value, list) and (name, key) in REPEATABLE_OPTIONS else [value[-1] if isinstance(value, list) else value]
                for item in values:
                    argv.extend([f"--{key}", item])
    return argv


def parse_flag(value: str) -> bool:
    normalized = value.strip().lower()
    if normalized in ("true", "1"):
        return True
    if normalized in ("false", "0"):
        return False
    raise ValueError("boolean flags accept only true, false, 1 or 0")


def select(group: str, run_db: bool) -> list[str]:
    if group == "all":
        wanted = set(GROUPS) if run_db else set(GROUPS) - {"db"}
    else:
        wanted = {group}
    return [name for name, (g, _) in TESTS.items() if g in wanted]


def check_ready(name: str, group: str, options: dict[str, str | list[str]]) -> str | None:
    """Return a skip reason, or None when the test can run."""
    missing = [f"--{key}" for key in REQUIRED.get(name, []) if key not in options]
    if missing:
        return "missing required " + " ".join(missing)
    build, toolchain = _build_paths()
    host = build / "x86_64" / "dnf-host.exe"
    if group in LOOSE_HOST_GROUPS and not host.is_file():
        return (
            "missing build; run: python -B tools/bootstrap.py && "
            "python -B tools/build_all.py"
        )
    if group == "gui":
        gui = options.get("gui")
        if gui is None and name in DEFAULT_GUI_TESTS:
            gui = str(build / "package" / "DNF-Native.exe")
        if gui is None:
            return "missing --gui <packaged exe>"
        if not isinstance(gui, str) or not Path(gui).is_file():
            return f"--gui does not exist: {gui}"
    if group == "package" and "package" not in options:
        return "missing --package <package dir>"
    if name in ("test_gui_metrics.py", "test_resource_encodings.py"):
        compiler = toolchain / "clang.exe"
        if not compiler.is_file():
            return f"missing compiler: {compiler}"
    return None


def _selftest_packaged_prerequisites(problems: list[str]) -> None:
    from unittest.mock import patch

    build, toolchain = _build_paths()
    gui = build / "package" / "DNF-Native.exe"
    clang = toolchain / "clang.exe"

    def expect(name, options, available, expected):
        with patch.object(Path, "is_file", lambda path: path in available):
            reason = check_ready(name, TESTS[name][0], options)
        if reason != expected:
            problems.append(f"{name}: expected {expected!r}, got {reason!r}")

    for name, options in (("test_gui_services.py", {"instance": "fixture"}),
                          ("test_gui_plugins.py", {"source-instance": "fixture"})):
        expect(name, options, {gui}, None)
        expect(name, options, set(), f"--gui does not exist: {gui}")

    expect("test_gui_long_path.py", {"gui": str(gui)}, {gui}, None)
    for name, options in (("test_gui_metrics.py", {"gui": str(gui), "instance": "fixture"}),
                          ("test_resource_encodings.py", {"package": str(gui.parent)})):
        expect(name, options, {gui}, f"missing compiler: {clang}")
        expect(name, options, {gui, clang}, None)


def selftest() -> int:
    """Internal consistency checks; no product build required."""
    problems: list[str] = []
    on_disk = {path.name for path in TESTS_DIR.glob("test_*.py")}
    missing = sorted(on_disk - set(TESTS))
    extra = sorted(set(TESTS) - on_disk)
    if missing:
        problems.append(f"manifest is missing tests: {missing}")
    if extra:
        problems.append(f"manifest lists unknown tests: {extra}")
    for name, (group, _) in TESTS.items():
        if group not in GROUPS:
            problems.append(f"{name}: unknown group {group}")
    argv = build_argv("test_gui_gameplay.py", {"gui": "g.exe", "instance": "i"})
    if argv[-4:] != ["--gui", "g.exe", "--instance", "i"]:
        problems.append(f"argv forwarding is wrong: {argv}")
    enabled = build_argv("test_files.py", {"build-only": "true"})
    disabled = build_argv("test_files.py", {"build-only": "0"})
    if enabled[-1:] != ["--build-only"] or len(disabled) != 3:
        problems.append(f"flag forwarding is wrong: enabled={enabled}, disabled={disabled}")
    path = "directory with spaces/gui.exe"
    path_argv = build_argv("test_gui_long_path.py", {"gui": path})
    if path_argv[-2:] != ["--gui", path]:
        problems.append(f"path forwarding is wrong: {path_argv}")
    repeated = build_argv("test_auction_catalog.py", {"pvf": ["one.pvf", "two.pvf"]})
    if repeated[-4:] != ["--pvf", "one.pvf", "--pvf", "two.pvf"]:
        problems.append(f"repeatable option forwarding is wrong: {repeated}")
    for name, keys in REQUIRED.items():
        if name not in TESTS:
            problems.append(f"REQUIRED lists an unknown test: {name}")
            continue
        for key in keys:
            if key not in TESTS[name][1]:
                problems.append(f"{name}: required --{key} is not an accepted option")
    argv = build_argv("test_vm.py", {"gui": "g.exe"})
    if len(argv) != 3:
        problems.append(f"forwarded an undeclared option: {argv}")
    db_tests = select("db", False)
    if not db_tests or any(TESTS[name][0] != "db" for name in db_tests):
        problems.append(f"explicit db selection is wrong: {db_tests}")
    if any(TESTS[name][0] == "db" for name in select("all", False)):
        problems.append("default all selection unexpectedly includes db tests")
    if check_ready("test_bridge.py", "db", {"db-config": "example.cnf"}) is not None:
        problems.append("db test with its required arguments is still skipped")
    _selftest_packaged_prerequisites(problems)
    for name in TESTS:
        if not (TESTS_DIR / name).is_file():
            problems.append(f"missing file {name}")
    for message in problems:
        print(f"error: {message}")
    print(f"test runner selftest: {len(TESTS)} scripts, {len(problems)} problems")
    return 1 if problems else 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--list", action="store_true", help="list tests and groups")
    parser.add_argument("--selftest", action="store_true", help="check the manifest only")
    parser.add_argument("--group", choices=GROUPS + ("all",), default="build")
    parser.add_argument("--run-db", action="store_true", help="include the db group for --group all")
    parser.add_argument("--arg", action="append", default=[], metavar="NAME=VALUE",
                        help="forward an option, e.g. --arg gui=../x/package/DNF-Native.exe")
    args = parser.parse_args()
    options: dict[str, str | list[str]] = {}
    for item in args.arg:
        if "=" not in item:
            parser.error(f"--arg expects NAME=VALUE: {item}")
        key, value = item.split("=", 1)
        if any((name, key) in REPEATABLE_OPTIONS for name in TESTS):
            previous = options.setdefault(key, [])
            if not isinstance(previous, list):
                parser.error(f"--arg {key} cannot mix scalar and repeated values")
            previous.append(value)
        else:
            options[key] = value
    flag_names = {option for _, option in FLAG_OPTIONS}
    for key, value in options.items():
        if key in flag_names:
            if not isinstance(value, str):
                parser.error(f"--arg {key} cannot be repeated")
            try:
                parse_flag(value)
            except ValueError as error:
                parser.error(f"--arg {key}={value}: {error}")

    if args.selftest:
        return selftest()
    if args.list:
        width = max(len(name) for name in TESTS)
        for name, (group, opts) in sorted(TESTS.items(), key=lambda item: (item[1][0], item[0])):
            extra = f"  [{' '.join('--' + o for o in opts)}]" if opts else ""
            print(f"{name:<{width}}  {group:<8}{extra}")
        groups = ", ".join(
            f"{group} {sum(g == group for g, _ in TESTS.values())}" for group in GROUPS
        )
        print(f"\n{len(TESTS)} scripts; groups: {groups}")
        return 0

    selected = select(args.group, args.run_db)
    passed: list[str] = []
    failed: list[tuple[str, int]] = []
    skipped: list[tuple[str, str]] = []
    for name in selected:
        group = TESTS[name][0]
        reason = check_ready(name, group, options)
        if reason:
            skipped.append((name, reason))
            continue
        argv = build_argv(name, options)
        print(f"run  {name}", flush=True)
        code = subprocess.run(argv, cwd=ROOT).returncode
        if code == 0:
            passed.append(name)
        else:
            failed.append((name, code))
            print(f"FAIL {name} (exit {code})", flush=True)

    print()
    for name, reason in skipped:
        print(f"SKIP {name}: {reason}")
    print(f"summary: {len(passed)} passed, {len(failed)} failed, {len(skipped)} skipped")
    if skipped:
        print("note: SKIP means prerequisites are missing; it does not mean the test passed.")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
