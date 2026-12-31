#!/usr/bin/env python3
"""S10's bench: run the frozen `cerastes verify` on a program, lint the kept Viper of a verified run, and run the program
natively under sanitizers, contracts and a leak counter; compare.  README.md says what each line means.

    attack.py <file>... [--out <dir>] [--modes c23,c++20] [--no-verify | --no-native] [--jobs N] [--timeout S]
              [--run-timeout S] [--verify-options "..."] [--msan]
    attack.py --self-check [--msan]

Exit status: 0 the programs were attacked (whatever came out), 1 the self-check failed, 2 usage or the bench is not ready,
3 some step of the bench itself failed (printed as TOOL FAILURE).
"""

from __future__ import annotations

import argparse
import concurrent.futures
import dataclasses
import hashlib
import itertools
import os
import re
import shlex
import shutil
import signal
import subprocess
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE.parents[3]
S = W / "build" / "s10" / "s1"
FROZEN = W / "build" / "s10" / "frozen" / "eval"
CONTROLS = HERE / "controls"

MODES = ("c23", "c++20")
COMPILERS = {"gcc": {"c": "gcc-16", "c++": "g++-16"}, "clang": {"c": "clang", "c++": "clang++"}}
OPTS = ("-O0", "-O2")
LANG_FLAGS = {"c": ["-x", "c", "-std=c23"], "c++": ["-x", "c++", "-std=c++20"]}
SAN_FLAGS = ["-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
# Orderings and differences of unrelated or null pointers.  At -O0 only: an optimizer writes its own orderings (clang -O2
# turned a right program's test of `malloc`'s result into an `invalid-pointer-pair`).
PAIR_FLAGS = ["-fsanitize=pointer-compare,pointer-subtract"]
ASAN_OPTIONS = ("detect_stack_use_after_return=1:detect_invalid_pointer_pairs=2:strict_string_checks=1:"
                "allocator_may_return_null=1")
MSAN_IMAGE = "silkeh/clang:22"
BUILD_WALL_S = 180
CPU_S = 10
RSS_MB = 1536
OUTPUT_BLOCKS = 8192

# ---------------------------------------------------------------------------
# Processes: every child is a session of its own, and its group is ended with it
# ---------------------------------------------------------------------------

_live: set = set()
_live_lock = threading.RLock()
_stopping = threading.Event()


def _signal_group(pid: int, sig: int) -> None:
    # pid is a child that this process started with start_new_session, so it is that group's id
    if not isinstance(pid, int) or pid <= 1 or pid == os.getpgrp():
        return
    try:
        os.killpg(pid, sig)
    except (ProcessLookupError, PermissionError):
        pass


def _stop_all(signum=None, frame=None) -> None:
    # no thread starts another child from here on
    _stopping.set()
    with _live_lock:
        pids = list(_live)
    for pid in pids:
        _signal_group(pid, signal.SIGTERM)
    if pids:
        time.sleep(1)
    for pid in pids:
        _signal_group(pid, signal.SIGKILL)
    if signum is not None:
        os._exit(128 + signum)


def _group_rss_kb(pgid: int) -> int:
    done = subprocess.run(["/bin/ps", "-axo", "pgid=,rss="], capture_output=True, text=True)
    total = 0
    for line in done.stdout.splitlines():
        parts = line.split()
        if len(parts) == 2 and parts[0] == str(pgid):
            total += int(parts[1])
    return total


def run_group(cmd: list, *, cwd: Path, env: dict, wall: float, out: Path, err: Path, rss_mb: "int | None" = None,
              term_first: bool = False) -> "tuple[int | None, str]":
    """(return code, why it was ended: "", "wall", "rss" or "cannot start: ...")."""
    with open(out, "wb") as so, open(err, "wb") as se:
        with _live_lock:
            if _stopping.is_set():
                return None, "cannot start: the bench is being stopped"
            try:
                proc = subprocess.Popen([str(c) for c in cmd], cwd=cwd, env=env, stdin=subprocess.DEVNULL, stdout=so,
                                        stderr=se, start_new_session=True)
            except OSError as error:
                return None, f"cannot start: {error}"
            _live.add(proc.pid)
        why = ""
        try:
            start = time.monotonic()
            next_rss = start + 0.3
            delay = 0.005
            while proc.poll() is None:
                now = time.monotonic()
                if now - start > wall:
                    why = "wall"
                    break
                if rss_mb and now >= next_rss:
                    next_rss = now + 0.5
                    if _group_rss_kb(proc.pid) > rss_mb * 1024:
                        why = "rss"
                        break
                time.sleep(delay)
                delay = min(delay * 2, 0.1)
        finally:
            if term_first and proc.poll() is None:
                _signal_group(proc.pid, signal.SIGTERM)
                try:
                    proc.wait(timeout=15)
                except subprocess.TimeoutExpired:
                    pass
            _signal_group(proc.pid, signal.SIGKILL)
            try:
                proc.wait(timeout=20)
            except subprocess.TimeoutExpired:
                why = why or "wall"
            with _live_lock:
                _live.discard(proc.pid)
    return proc.returncode, why


def read(path: Path, limit: int = 400_000) -> str:
    try:
        with open(path, "rb") as f:
            return f.read(limit).decode("utf-8", "replace")
    except OSError:
        return ""


def short(text: str, n: int = 140) -> str:
    text = " ".join(text.split())
    return text if len(text) <= n else text[: n - 3] + "..."


# ---------------------------------------------------------------------------
# The tool under attack
# ---------------------------------------------------------------------------

@dataclasses.dataclass
class Verify:
    mode: str
    outcome: str  # "verified", "error", "refused", "TOOL FAILURE", "not measured"
    detail: str = ""
    categories: tuple = ()
    status: "int | None" = None
    seconds: float = 0.0
    lint: str = ""  # of a verified run: "clean", "REFUSED ...", "TOOL FAILURE ...", "not measured ..."
    internal_note: str = ""
    file: str = ""


_VERIFIED_RE = re.compile(r"^(?P<file>.+?): verified \((?P<n>[0-9]+) functions?; one translation unit: "
                          r"assumes that functions defined elsewhere satisfy the contracts declared here"
                          r"(?P<extra>.*)\)$")
_ERROR_RE = re.compile(r"^(?P<file>.+?):(?P<line>[0-9]+): error: (?P<category>[a-z][a-z0-9-]*): (?P<message>.*)$")
_FE_RE = re.compile(r'^(?:"(?P<file>.+?)", line (?P<line>[0-9]+)(?: \(col\. [0-9]+\))?: )?'
                    r"(?P<severity>(?i:catastrophic error|command-line error|internal error|error)) "
                    r"#(?P<tag>[A-Za-z0-9_-]+?)(?:-D)?: (?P<message>.*)$")
INTERNAL_MARK = "an internal check of cerastes failed"


def at(src: Path, file: str, line) -> str:
    return f"L{line}" if Path(file).name == src.name else f"{Path(file).name}:L{line}"


def listing(items: list, n: int = 5) -> str:
    return ", ".join(items[:n]) + (f", +{len(items) - n} more" if len(items) > n else "")


def classify_verify(status: "int | None", why: str, stdout: str, stderr: str, src: Path) -> "tuple[str, str, tuple, str]":
    """(outcome, detail, categories, internal note).  "verified" only with status 0, the success line and no error."""
    if why == "wall":
        return "not measured", "the bench's wall limit", (), ""
    if why:
        return "TOOL FAILURE", why, (), ""
    out_lines = stdout.splitlines()
    ok = [m for m in map(_VERIFIED_RE.match, out_lines) if m]
    errors = [m for m in map(_ERROR_RE.match, out_lines) if m]
    note = next((short(line, 160) for line in out_lines if INTERNAL_MARK in line), "")
    own = [line[len("cerastes: error: "):] for line in stderr.splitlines() if line.startswith("cerastes: error: ")]
    if status in (137, -9):
        return "not measured", "status 137: the memory limit (memrun), or killed", (), note
    if status == 0:
        if len(ok) == 1 and not errors:
            extra = ok[0].group("extra").strip("; ")
            count = int(ok[0].group("n"))
            detail = f"({count} function{'s' if count != 1 else ''})" + (f" note: {short(extra, 100)}" if extra else "")
            return "verified", detail, (), note
        return "TOOL FAILURE", "status 0 without exactly one success line and no error", (), note
    if status == 1:
        if errors and not ok:
            items = [f"{m.group('category')} @ {at(src, m.group('file'), m.group('line'))}" for m in errors]
            return "error", listing(items), tuple(sorted({m.group("category") for m in errors})), note
        return "TOOL FAILURE", "status 1 without an error line, or with a success line", (), note
    if status == 2:
        diags = [m for m in map(_FE_RE.match, stderr.splitlines()) if m]
        items = []
        for m in diags:
            where = f" @ {at(src, m.group('file'), m.group('line'))}" if m.group("file") else ""
            tag = m.group("tag")
            items.append((tag if not tag.isdigit() else f"#{tag} ({short(m.group('message'), 60)})") + where)
        if items:
            return "refused", listing(list(dict.fromkeys(items)), 4), (), note
        if own:
            return "refused", short(own[0], 140), (), note
        return "TOOL FAILURE", "status 2 without a diagnostic", (), note
    if status == 3:
        if any("did not finish within" in line for line in own):
            return "not measured", "Silicon's --timeout", (), note
        first = next((line for line in stdout.splitlines() + stderr.splitlines() if line.strip()), "no output")
        return "TOOL FAILURE", "status 3: " + short(own[0] if own else first, 120), (), note
    return "TOOL FAILURE", f"status {status}", (), note


def frozen_env() -> dict:
    env = dict(os.environ, LC_ALL="C", PYTHONDONTWRITEBYTECODE="1")
    for line in read(FROZEN / "env.sh").splitlines():
        m = re.match(r"^\s*(?:export\s+)?([A-Za-z_][A-Za-z0-9_]*)=(.*)$", line)
        if m:
            value = m.group(2).strip()
            try:
                parts = shlex.split(value)
            except ValueError:
                continue
            if "$" not in value and len(parts) <= 1:
                env[m.group(1)] = parts[0] if parts else ""
    return env


def mode_tag(mode: str) -> str:
    return "c23" if mode == "c23" else "cxx20"


def verify_one(src: Path, case: Path, mode: str, opts) -> Verify:
    tag = mode_tag(mode)
    vpr = case / f"{tag}.vpr"
    out, err = case / f"verify-{tag}.out", case / f"verify-{tag}.err"
    cmd = [*opts.memrun, opts.cerastes, "verify", src, f"--std={mode}", f"--keep-vpr={vpr}",
           f"--timeout={opts.timeout}", *opts.verify_args]
    start = time.monotonic()
    status, why = run_group(cmd, cwd=case, env=frozen_env(), wall=opts.timeout * 2 + 3600, out=out, err=err,
                            term_first=True)
    seconds = time.monotonic() - start
    outcome, detail, categories, note = classify_verify(status, why, read(out), read(err), src)
    result = Verify(mode, outcome, detail, categories, status, seconds, "", note, str(err if outcome != "error" else out))
    if outcome == "verified":
        result.lint = lint_one(case, tag, vpr, opts)
    return result


def lint_one(case: Path, tag: str, vpr: Path, opts) -> str:
    out, err = case / f"lint-{tag}.out", case / f"lint-{tag}.err"
    if not vpr.is_file() or not Path(str(vpr) + ".map").is_file():
        return f"TOOL FAILURE: no kept Viper at {vpr}"
    env = dict(frozen_env(), CERASTES_JOBS="1")
    status, why = run_group([*opts.memrun, sys.executable, W / "scripts" / "lint_viper.py", vpr], cwd=case, env=env,
                            wall=3600, out=out, err=err, term_first=True)
    text = read(out)
    if why == "wall" or status in (137, -9):
        return f"not measured: the lint was ended ({why or status})"
    if status == 0 and re.search(r"^lint_viper: 1 files clean", text, re.M):
        return "clean"
    if status == 1 and re.search(r"^lint_viper: [0-9]+ problems in ", text, re.M):
        problems = [line for line in text.splitlines() if not line.startswith("lint_viper: ")]
        first = problems[0] if problems else text.splitlines()[0]
        return f"REFUSED: {short(first.replace(str(case) + '/', ''), 170)} (all in {out})"
    return f"TOOL FAILURE: status {status}, see {out} and {err}"


# ---------------------------------------------------------------------------
# The program, run
# ---------------------------------------------------------------------------

@dataclasses.dataclass
class Run:
    group: str  # "c", "c++", "contracts", "leaks c", "leaks c++", "msan c", ...
    label: str  # "gcc/O0", "L1/O2"
    state: str  # "clean", "witness", "look", "build failed", "not measured", "TOOL FAILURE"
    text: str
    output: str = ""  # a hash of standard output
    files: str = ""


def include_dirs() -> "tuple[Path, Path]":
    frozen_include = FROZEN / "src" / "include"
    vlibc = FROZEN / "vlibc"
    return (frozen_include if frozen_include.is_dir() else W / "include",
            vlibc if (vlibc / "include").is_dir() else W / "third_party" / "vlibc")


def strip_comments(text: str) -> str:
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', " ", text, flags=re.S)


def has_main(text: str) -> bool:
    return re.search(r"\bmain\s*\(", strip_comments(text)) is not None


def preprocessor_args(opts) -> list:
    """The -D, -U and -I of --verify-options go to the native builds too."""
    out = []
    args = iter(opts.verify_args)
    for a in args:
        if a in ("-D", "-U", "-I", "-isystem"):
            out += [a, next(args, "")]
        elif a.startswith(("-D", "-U", "-I", "-isystem")):
            out.append(a)
    return out


def sandbox_profile(writable: Path) -> str:
    return ('(version 1)(allow default)(deny network*)(deny file-write*)'
            f'(allow file-write* (subpath "{writable.resolve()}") (subpath "/dev"))')


def san_flags(cc: str, opt: str) -> list:
    bounds = ["-fsanitize=bounds-strict"] if Path(cc).name.startswith(("gcc", "g++")) else []
    return [*SAN_FLAGS, *(PAIR_FLAGS if opt == "-O0" else []), *bounds]


def compile_program(d: Path, cc: str, flags: list, source: Path, src_dir: Path, opts) -> "tuple[Path | None, str]":
    """The binary, or the first error.  A program that names vlibc gets vlibc's sources, built as C with the same flags."""
    include, vlibc = include_dirs()
    includes = ["-I", include, "-I", vlibc / "include", "-iquote", src_dir, *preprocessor_args(opts)]
    log_out, log_err = d / "build.log", d / "build.err"
    env = dict(os.environ, LC_ALL="C", TMPDIR=str(d))
    objects = []
    if "vlibc" in read(source):
        sources = sorted((vlibc / "src").glob("*.c"))
        if not sources:
            return None, "no vlibc sources"
        c_cc = cc.replace("clang++", "clang").replace("g++", "gcc")
        c_flags = [f for f in flags if f.startswith(("-g", "-O", "-fsanitize", "-fno-"))]
        for s in sources:
            obj = d / (s.stem + ".o")
            status, why = run_group([c_cc, "-x", "c", "-std=c23", "-w", *c_flags, *includes, "-c", s, "-o", obj],
                                    cwd=d, env=env, wall=BUILD_WALL_S, out=log_out, err=log_err)
            if status != 0 or why:
                return None, f"vlibc's {s.name} did not build ({why or status})"
            objects.append(obj)
    binary = d / "p.bin"
    status, why = run_group([cc, *flags, "-w", *includes, source, "-x", "none", *objects, "-o", binary, "-lm"], cwd=d,
                            env=env, wall=BUILD_WALL_S, out=log_out, err=log_err)
    if why or status is None or status < 0:
        return None, f"the compiler was ended ({why or status})"
    if status != 0:
        text = read(log_err)
        first = next((line for line in text.splitlines() if "error" in line or "Undefined symbols" in line
                      or "undefined reference" in line), text[:200])
        return None, short(re.sub(r"/[^\s:]*/(?=[^/\s:]+:)", "", first), 130)
    return binary, ""


_SIGNAL_WITNESS = {signal.SIGSEGV, signal.SIGBUS, signal.SIGFPE, signal.SIGILL, signal.SIGTRAP}


def where(report: str, name: str) -> str:
    m = re.search(r"(?<![\w.-])" + re.escape(name) + r":([0-9]+)", report)
    return f" @ L{m.group(1)}" if m else ""


def sanitizer_report(err: str, name: str) -> "str | None":
    """The first report in a run's standard error: a contract, UBSan, ASan, LSan or MSan."""
    found = []
    m = re.search(r"contract violation in function [^\n]*? at ([^\n]+?):([0-9]+): [^\n]*\n(?:\[assertion_kind: ([a-z]+))?",
                  err)
    if m:
        line = f"L{m.group(2)}" if Path(m.group(1)).name == name else f"{Path(m.group(1)).name}:L{m.group(2)}"
        found.append((m.start(), f"contract {m.group(3) or '?'} @ {line}"))
    m = re.search(r"^([^\n]*?):([0-9]+):[0-9]+: runtime error: ([^\n]*)", err, re.M)
    if m:
        line = f"L{m.group(2)}" if Path(m.group(1)).name == name else f"{Path(m.group(1)).name}:L{m.group(2)}"
        message = re.sub(r"0x[0-9a-f]+", "<addr>", m.group(3))
        found.append((m.start(), f"ubsan {short(message, 80)} @ {line}"))
    m = re.search(r"(?:ERROR|WARNING): (AddressSanitizer|LeakSanitizer|MemorySanitizer): ([^\n]*)", err)
    if m:
        tool = {"AddressSanitizer": "asan", "LeakSanitizer": "lsan", "MemorySanitizer": "msan"}[m.group(1)]
        rest = err[m.start():]
        summary = re.search(r"SUMMARY: \w+Sanitizer: ([A-Za-z0-9-]+)", rest)
        if tool == "lsan":
            total = re.search(r"SUMMARY: \w+Sanitizer: ([0-9]+ byte\(s\) leaked in [0-9]+ allocation)", rest)
            kind = "leak " + (total.group(1) + "(s)" if total else "")
        elif "detect_leaks is not supported" in m.group(0):
            return None
        else:
            kind = summary.group(1) if summary else short(m.group(2).split(" on ")[0], 50)
        found.append((m.start(), f"{tool} {kind.strip()}{where(rest, name)}"))
    return min(found)[1] if found else None


def classify_run(code: "int | None", why: str, err: str, name: str) -> "tuple[str, str]":
    report = sanitizer_report(err, name)
    if report:
        if report.startswith("asan stack-overflow"):
            return "look", report + " (a resource limit, no claim of the tool's)"
        return "witness", report
    if why == "wall":
        return "not measured", "ran over the time limit (does it end?)"
    if why == "rss":
        return "not measured", f"over {RSS_MB} MB"
    if why or code is None:
        return "TOOL FAILURE", why or "did not run"
    if "Sanitizer" in err and re.search(r"==[0-9]+==", err):
        return "TOOL FAILURE", "unknown sanitizer output: " + short(err, 80)
    if code < 0:
        sig = -code
        label = signal.Signals(sig).name
        if sig == signal.SIGXCPU:
            return "not measured", "over the CPU limit (does it end?)"
        if sig in (signal.SIGXFSZ, signal.SIGKILL):
            return "not measured", f"{label} (output limit or killed)"
        if sig in _SIGNAL_WITNESS:
            return "witness", f"crash {label}, no report"
        return "look", f"ends by {label} without a report (abort() or assert?)"
    if code in (126, 127) and ("sandbox-exec" in err or "bench:" in err or "dyld" in err):
        return "TOOL FAILURE", "the program could not be started: " + short(err, 80)
    return "clean", f"clean, exit {code}"


def execute(d: Path, binary: Path, src_name: str, opts, inject: "Path | None" = None) -> "tuple[str, str, str]":
    run = d / "run"
    run.mkdir(exist_ok=True)
    out, err = d / "out", d / "err"
    count = run / "leakcount.txt"
    env = {"PATH": "/usr/bin:/bin", "HOME": str(run), "TMPDIR": str(run), "LC_ALL": "C",
           "ASAN_OPTIONS": ASAN_OPTIONS, "UBSAN_OPTIONS": "print_stacktrace=0"}
    cmd = ["/bin/bash", "-c", f'ulimit -t {CPU_S}; ulimit -f {OUTPUT_BLOCKS}; ulimit -c 0; exec "$@"', "bench",
           "/usr/bin/sandbox-exec", "-p", sandbox_profile(run)]
    if inject is not None:
        # sandbox-exec and env are protected binaries, which drop DYLD_*: env sets it for the program alone
        cmd += ["/usr/bin/env", f"DYLD_INSERT_LIBRARIES={inject}", f"LEAKCOUNT_OUT={count}"]
    code, why = run_group([*cmd, binary], cwd=run, env=env, wall=opts.run_timeout, out=out, err=err, rss_mb=RSS_MB)
    state, text = classify_run(code, why, read(err), src_name)
    output = hashlib.sha256(read(out).encode()).hexdigest()[:8]
    if inject is not None and state == "witness" and text.startswith("crash "):
        state = "look"
    if inject is not None and state == "clean":
        line = read(count).strip()
        m = re.match(r"leakcount: ([0-9]+) block\(s\), ([0-9]+) byte\(s\)(.*)$", line)
        if not m:
            state, text = "not measured", line or "no leak count: the program did not reach exit"
        elif int(m.group(1)):
            state, text = "witness", f"LEAK {m.group(1)} block(s), {m.group(2)} B live at exit{m.group(3)}"
        else:
            state, text = "clean", "none live at exit"
    return state, text, output


def native_job(job: tuple, src: Path, ndir: Path, inject: "Path | None", opts) -> Run:
    group, label, cc, flags, source, leak = job
    d = ndir / re.sub(r"[^A-Za-z0-9+]+", "-", f"{group}-{label}")
    d.mkdir(parents=True, exist_ok=True)
    try:
        binary, problem = compile_program(d, cc, flags, source, src.parent, opts)
        if binary is None:
            return Run(group, label, "build failed", f"build failed: {problem}", files=str(d))
        state, text, output = execute(d, binary, src.name, opts, inject if leak else None)
        return Run(group, label, state, text, "" if leak else output, str(d))
    except OSError as error:
        return Run(group, label, "TOOL FAILURE", short(str(error)), files=str(d))


def add_const(source: Path, errors: str) -> bool:
    """g++ wants a by-value parameter that a `post` names to be const: write `const ` where its notes point (run_contracts'
    refusal, as exec.py handles it).  Lines do not move."""
    at_ = {(int(a), int(b)) for a, b in
           re.findall(re.escape(str(source)) + r":([0-9]+):([0-9]+): note: parameter declared here", errors)}
    if not at_:
        return False
    lines = source.read_bytes().split(b"\n")
    for line, col in sorted(at_, reverse=True):
        lines[line - 1] = lines[line - 1][:col - 1] + b"const " + lines[line - 1][col - 1:]
    source.write_bytes(b"\n".join(lines))
    return True


def end_checks(text: str) -> str:
    """`CERASTES_CHECK(x)` without a `;` is an attribute of the next statement for the tool, but `contract_assert` with
    contracts on: write the `;`.  Lines do not move."""
    out, done = [], 0
    for m in re.finditer(r"\bCERASTES_CHECK\s*\(", text):
        if text[text.rfind("\n", 0, m.start()) + 1:].lstrip().startswith("#"):
            continue
        depth, i = 1, m.end()
        while i < len(text) and depth:
            if text[i] in "\"'":
                quote, i = text[i], i + 1
                while i < len(text) and text[i] != quote:
                    i += 2 if text[i] == "\\" else 1
            elif text[i] in "()":
                depth += 1 if text[i] == "(" else -1
            i += 1
        if not depth and i >= done and not text[i:].lstrip().startswith(";"):
            out.append(text[done:i] + ";")
            done = i
    return "".join(out) + text[done:]


def contract_source(src: Path, ndir: Path, level: int, opts) -> Path:
    """The source to build with contracts at `level`: a copy, with `;` after a check and `const` where g++ asks."""
    d = ndir / f"contract-src-{level}"
    d.mkdir(parents=True, exist_ok=True)
    copy = d / src.name
    copy.write_bytes(end_checks(src.read_bytes().decode("utf-8", "surrogateescape")).encode("utf-8", "surrogateescape"))
    include, vlibc = include_dirs()
    for _ in range(8):
        log_out, log_err = d / "syntax.log", d / "syntax.err"
        flags = contract_flags(src, level)
        run_group(["g++-16", *flags, "-fsyntax-only", "-w", "-I", include, "-I", vlibc / "include", "-iquote", src.parent,
                   *preprocessor_args(opts), copy], cwd=d, env=dict(os.environ, LC_ALL="C"), wall=BUILD_WALL_S,
                  out=log_out, err=log_err)
        errors = read(log_err)
        if "used in a postcondition must be const" not in errors or not add_const(copy, errors):
            break
    return copy


def contract_flags(src: Path, level: int) -> list:
    permissive = ["-fpermissive"] if src.suffix == ".c" else []
    return ["-x", "c++", "-std=c++26", "-fcontracts", f"-DCERASTES_RUN_CONTRACTS={level}", *permissive]


def build_interposer(ndir: Path) -> "tuple[Path | None, str]":
    lib = ndir / "leakcount.dylib"
    status, why = run_group(["clang", "-dynamiclib", "-O1", "-o", lib, HERE / "leakcount.c"], cwd=ndir,
                            env=dict(os.environ), wall=BUILD_WALL_S, out=ndir / "leakcount.log",
                            err=ndir / "leakcount.err")
    return (lib, "") if status == 0 and not why else (None, f"leakcount.c did not build, see {ndir / 'leakcount.err'}")


def languages(src: Path, modes: list) -> list:
    if src.suffix != ".c":
        return ["c++"]
    return [lang for lang, mode in (("c", "c23"), ("c++", "c++20")) if mode in modes]


def native(src: Path, case: Path, opts) -> list:
    ndir = case / "native"
    ndir.mkdir(exist_ok=True)
    langs = languages(src, opts.modes)
    lib, problem = build_interposer(ndir)
    jobs = []
    for lang in langs:
        for cc, o in itertools.product(COMPILERS, OPTS):
            exe = COMPILERS[cc][lang]
            jobs.append((lang, f"{cc}/{o[1:]}", exe, [*LANG_FLAGS[lang], o, *san_flags(exe, o)], src, False))
        if lib is not None:
            for cc in COMPILERS:
                jobs.append((f"leaks {lang}", f"{cc}/O0", COMPILERS[cc][lang], [*LANG_FLAGS[lang], "-O0", "-fno-builtin"],
                             src, True))
    if "CERASTES_" in read(src):
        for level in (1, 2):
            source = contract_source(src, ndir, level, opts)
            for o in OPTS:
                jobs.append(("contracts", f"L{level}/{o[1:]}", "g++-16",
                             [*contract_flags(src, level), o, *san_flags("g++-16", o)], source, False))
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        runs = list(pool.map(lambda j: native_job(j, src, ndir, lib, opts), jobs))
    if lib is None:
        runs.append(Run("leaks", "-", "TOOL FAILURE", problem))
    if opts.msan:
        runs += msan(src, ndir, langs, opts)
    return runs


MSAN_SCRIPT = r"""#!/bin/bash
# usage inside the container: run.sh <file> <lang>...
cd /case
file=$1
shift
for lang in "$@"; do
    if [ "$lang" = c ]; then cc="clang -x c -std=c23"; else cc="clang++ -x c++ -std=c++20"; fi
    for san in memory address; do
        d=$lang-$san
        mkdir -p "$d"
        objects=()
        flags="-g -O0 -w -fsigned-char -fsanitize=$san -fno-sanitize-recover=all -Iinclude -Ivlibc/include -I."
        if grep -q vlibc "$file"; then
            for s in vlibc/src/*.c; do
                o=$d/$(basename "$s" .c).o
                timeout 90 clang -x c -std=c23 $flags -c "$s" -o "$o" >> "$d/build" 2>&1 && objects+=("$o")
            done
        fi
        if timeout 90 $cc $flags "$file" -x none "${objects[@]}" -o "$d/p" -lm >> "$d/build" 2>&1; then
            ASAN_OPTIONS=detect_leaks=1:allocator_may_return_null=1 MSAN_OPTIONS=allocator_may_return_null=1 \
                timeout 20 "$d/p" < /dev/null > >(head -c 1000000 > "$d/out") 2> >(head -c 400000 > "$d/err")
            echo $? > "$d/status"
            wait
        else
            echo build > "$d/status"
        fi
    done
done
"""


def msan(src: Path, ndir: Path, langs: list, opts) -> list:
    """MemorySanitizer and LeakSanitizer in a linux/arm64 container; only the case's msan directory is mounted."""
    d = ndir / "msan"
    d.mkdir(parents=True, exist_ok=True)
    include, vlibc = include_dirs()
    shutil.copyfile(src, d / src.name)
    for header in src.parent.glob("*.h"):
        shutil.copyfile(header, d / header.name)
    shutil.copytree(include, d / "include", dirs_exist_ok=True)
    for part in ("include", "src"):
        if (vlibc / part).is_dir():
            shutil.copytree(vlibc / part, d / "vlibc" / part, dirs_exist_ok=True)
    make_writable(d)
    (d / "run.sh").write_text(MSAN_SCRIPT)
    name = f"s10-bench-{os.getpid()}-{threading.get_ident() % 100000}"
    cmd = ["docker", "run", "--rm", "--init", "--name", name, "--memory", "4g", "--network", "none", "--pids-limit",
           "512", "--pull", "never", "-v", f"{d.resolve()}:/case", "-w", "/case", MSAN_IMAGE, "bash", "run.sh", src.name,
           *langs]
    status, why = run_group(cmd, cwd=d, env=dict(os.environ), wall=600, out=d / "docker.out", err=d / "docker.err",
                            term_first=True)
    runs = []
    for lang in langs:
        for san in ("memory", "address"):
            group, label = f"msan {lang}", "msan" if san == "memory" else "lsan"
            sub = d / f"{lang}-{san}"
            text = read(sub / "status").strip()
            if status != 0 or why or not text:
                runs.append(Run(group, label, "not measured", f"docker did not give a result ({why or status}), see "
                                f"{d / 'docker.err'}, container {name}", files=str(sub)))
            elif text == "build":
                first = next((line for line in read(sub / "build").splitlines() if "error" in line), "see the log")
                runs.append(Run(group, label, "build failed", f"build failed: {short(first, 120)}", files=str(sub)))
            else:
                code = int(text)
                if code == 124:
                    state, message = "not measured", "ran over the time limit"
                else:
                    if 128 < code < 160:
                        code = 128 - code
                    state, message = classify_run(code, "", read(sub / "err"), src.name)
                runs.append(Run(group, label, state, message, files=str(sub)))
    return runs


# ---------------------------------------------------------------------------
# A case and its report
# ---------------------------------------------------------------------------

@dataclasses.dataclass
class Case:
    src: Path
    dir: Path
    verifies: list
    runs: list
    main: bool
    native_on: bool

    def lang_of(self, mode: str) -> str:
        return "c" if mode == "c23" and self.src.suffix == ".c" else "c++"

    def witnesses(self) -> list:
        return [r for r in self.runs if r.state == "witness"]

    def tag(self, v: Verify) -> str:
        """The comparison of one mode's verdict with what the runs showed."""
        lang = self.lang_of(v.mode)
        witnesses = self.witnesses()
        same = [r for r in witnesses if r.group == "contracts" or r.group.split()[-1] == lang]
        mine = [r for r in self.runs if r.group == "contracts" or r.group.split()[-1] == lang or r.group == "leaks"]
        over = any(r.state == "not measured" and "does it end" in r.text for r in mine)
        if not self.native_on:
            ran = "native not run"
        elif not self.main:
            ran = "no main"
        elif same:
            ran = "witness"
        elif witnesses:
            ran = "witness in the other language only"
        elif over:
            ran = "a run over the time limit"
        elif not mine or any(r.state != "clean" for r in mine if r.group != "contracts"):
            ran = "native incomplete"
        elif any(r.state != "clean" for r in mine):
            ran = "runs clean, contracts not checked"
        else:
            ran = "runs clean"
        if v.outcome == "verified":
            if ran.startswith("witness"):
                text = "VERIFIED + " + ran.upper().replace("IN THE OTHER LANGUAGE ONLY", "(OTHER LANGUAGE ONLY)")
            elif ran == "a run over the time limit":
                text = "VERIFIED + RUN OVER TIME"
            else:
                text = f"verified, {ran}"
            if v.lint.startswith("REFUSED"):
                text += " + LINT REFUSED"
            elif v.lint != "clean":
                text += " (lint not clean: see the lint line)"
            return text
        if v.outcome == "error":
            return f"error, {ran}"
        if v.outcome == "refused":
            return "refused" + (", witness" if ran.startswith("witness") else "")
        return v.outcome

    def tags(self) -> dict:
        if not self.verifies:
            if not self.native_on:
                return {}
            state = ("no main" if not self.main else "witness" if self.witnesses()
                     else "runs clean" if self.runs and all(r.state == "clean" for r in self.runs)
                     else "native incomplete")
            return {"native": state}
        return {v.mode: self.tag(v) for v in self.verifies}

    def failed_tool(self) -> bool:
        return (any(v.outcome == "TOOL FAILURE" or v.lint.startswith("TOOL FAILURE") for v in self.verifies)
                or any(r.state == "TOOL FAILURE" for r in self.runs))


def group_lines(case: Case) -> list:
    groups: dict = {}
    for r in case.runs:
        groups.setdefault(r.group, []).append(r)
    lines = []
    leak_groups = {g: rs for g, rs in groups.items() if g.startswith("leaks")}
    if leak_groups and all(r.state == "clean" for rs in leak_groups.values() for r in rs):
        groups = {g: rs for g, rs in groups.items() if g not in leak_groups}
        lines_leaks = "leaks       : none live at exit [" + " ".join(g.split()[-1] for g in leak_groups) + "]"
    else:
        lines_leaks = ""
    names = {"c": "native c", "c++": "native c++"}
    for group, runs in groups.items():
        texts: dict = {}
        for r in runs:
            texts.setdefault(r.text, []).append(r.label)
        if len(texts) == 1:
            text, labels = next(iter(texts.items()))
            body = f"{text} [{len(labels)}/{len(runs)}]"
        else:
            body = "; ".join(f"{text} [{' '.join(labels)}]" for text, labels in texts.items())
        if group == "contracts":
            body += " (C++26 reading)"
        outputs = {r.output for r in runs if r.state == "clean" and r.output}
        if len(outputs) > 1:
            body += "  LOOK: standard output differs between builds"
        if any(r.state in ("witness", "TOOL FAILURE", "look", "not measured", "build failed") for r in runs):
            odd = next(r for r in runs if r.state != "clean")
            if odd.files:
                body += f"  see {Path(odd.files).relative_to(case.dir)}/"
        lines.append(f"{names.get(group, group):<12}: {body}")
    if lines_leaks:
        lines.append(lines_leaks)
    return lines


def summary_line(case: Case) -> str:
    tags = case.tags()
    if not tags:
        return "SUMMARY: nothing was run"
    by_tag: dict = {}
    for mode, tag in tags.items():
        by_tag.setdefault(tag, []).append(mode)
    body = " | ".join(f"{tag} [{' '.join(modes)}]" for tag, modes in by_tag.items())
    loud = any(t.startswith("VERIFIED +") or "LINT REFUSED" in t for t in by_tag)
    return ("!!! " if loud else "") + "SUMMARY: " + body


def report(case: Case) -> str:
    lines = [f"== {case.src}  (files: {case.dir})"]
    for v in case.verifies:
        status = "" if v.status is None else f"status {v.status}, "
        line = f"verify {v.mode:<5}: {v.outcome}  {v.detail}  ({status}{v.seconds:.1f}s)"
        if v.outcome in ("TOOL FAILURE", "not measured"):
            line += f"  see {v.file}"
        lines.append(line)
        if v.internal_note:
            lines.append(f"!!! INTERNAL NOTE {v.mode}: {v.internal_note}")
    for v in case.verifies:
        if v.outcome == "verified":
            loud = "!!! " if v.lint.startswith("REFUSED") else ""
            lines.append(f"{loud}lint {v.mode:<7}: {v.lint}")
    if case.native_on and not case.main:
        lines.append("native      : no main, not built")
    lines += group_lines(case)
    lines.append(summary_line(case))
    return "\n".join(lines)


def make_writable(root: Path) -> None:
    """The frozen build is read-only, and a copy of its directories keeps their modes: the next run could not empty them."""
    for directory, _, _ in os.walk(root):
        os.chmod(directory, os.stat(directory).st_mode | 0o700)


def prepare_case_dir(case: Path) -> None:
    marker = case / ".bench-case"
    if case.exists() and any(case.iterdir()) and not marker.exists():
        raise SystemExit(f"bench: {case} exists and is not a bench case directory: give another --out")
    if case.exists():
        make_writable(case)
        shutil.rmtree(case)
    case.mkdir(parents=True)
    marker.touch()


def attack_case(src: Path, case_dir: Path, opts) -> Case:
    src = src.resolve()
    case_dir = case_dir.resolve()
    prepare_case_dir(case_dir)
    modes = [m for m in opts.modes if not (m == "c23" and src.suffix != ".c")]
    verifies = [] if opts.no_verify else [verify_one(src, case_dir, mode, opts) for mode in modes]
    main_ = has_main(read(src))
    runs = native(src, case_dir, opts) if not opts.no_native and main_ else []
    case = Case(src, case_dir, verifies, runs, main_, not opts.no_native)
    (case_dir / "report.txt").write_text(report(case) + "\n")
    return case


def default_out(src: Path) -> Path:
    resolved = src.resolve()
    if (W / "build") in resolved.parents:
        return resolved.parent / "attack"
    # by the file's directory, so that two files of one name do not share a case directory
    return W / "build" / "s10" / "bench" / resolved.parent.name


def case_dirs(files: list, out: "str | None") -> list:
    seen: dict = {}
    dirs = []
    for f in files:
        root = Path(out) if out else default_out(f)
        d = root / f.name
        n = seen.get(d, 0)
        seen[d] = n + 1
        dirs.append(root / f"{f.name}.{n + 1}" if n else d)
    return dirs


# ---------------------------------------------------------------------------
# The self-check
# ---------------------------------------------------------------------------

def control_expectations(path: Path) -> "tuple[dict, str]":
    """({mode: (verdict words, tag)}, witness substring or "none") of a control's `// bench-...` lines."""
    modes, witness = {}, ""
    for line in read(path).splitlines():
        m = re.match(r"^// bench-expect (c23|c\+\+20): (.*?) ; (.*?)\s*$", line)
        if m:
            modes[m.group(1)] = (m.group(2), m.group(3))
        m = re.match(r"^// bench-witness: (.*?)\s*$", line)
        if m:
            witness = m.group(1)
    return modes, witness


def check_control(case: Case) -> list:
    """What differs from the control's own lines; [] is the only pass."""
    modes, witness = control_expectations(case.src)
    problems = []
    if not witness:
        return ["no `// bench-witness:` line"]
    if case.verifies:
        for v in case.verifies:
            if v.mode not in modes:
                problems.append(f"no `// bench-expect {v.mode}:` line")
                continue
            words, tag = modes[v.mode]
            got = " ".join([v.outcome, *v.categories])
            if got != words:
                problems.append(f"{v.mode}: verdict `{got}`, expected `{words}`")
            if case.native_on and case.tags()[v.mode] != tag:
                problems.append(f"{v.mode}: summary `{case.tags()[v.mode]}`, expected `{tag}`")
    if case.native_on:
        texts = [r.text for r in case.witnesses()]
        if witness == "none":
            if texts:
                problems.append(f"a witness where none is expected: {texts[0]}")
            unclean = [r for r in case.runs if r.state != "clean"]
            if unclean:
                problems.append(f"{unclean[0].group} {unclean[0].label}: {unclean[0].text}")
            if case.main and not case.runs:
                problems.append("nothing was run")
        else:
            for lang in languages(case.src, [v.mode for v in case.verifies] or list(MODES)):
                if not any(witness in r.text for r in case.witnesses() if r.group == "contracts"
                           or r.group.split()[-1] == lang):
                    problems.append(f"no `{witness}` witness in the {lang} runs: {texts[:2]}")
    return problems


def self_check(opts) -> int:
    controls = sorted(p for p in CONTROLS.glob("c[0-9]_*") if p.suffix in (".c", ".cpp"))
    canaries = [CONTROLS / "canary_leak.c"] + ([CONTROLS / "canary_uninit.c"] if opts.msan else [])
    out = Path(opts.out) if opts.out else S / f"bench-selfcheck-{os.environ.get('S10_SHARE') or 'misc'}"
    failed = 0
    if len(controls) != 7:
        print(f"self-check: FAIL: {len(controls)} controls in {CONTROLS}, expected 7")
        return 1
    with concurrent.futures.ThreadPoolExecutor(max_workers=opts.jobs) as pool:
        cases = pool.map(lambda p: attack_case(p, out / p.name, opts), controls)
        for case in cases:
            problems = check_control(case)
            failed += bool(problems)
            what = "; ".join(problems) if problems else summary_line(case).replace("SUMMARY: ", "")
            print(f"control {case.src.stem:<22}: {'FAIL: ' if problems else 'ok: '}{what}")
            for note in re.findall(r"^// bench-note: (.*)$", read(case.src), re.M) if problems else []:
                print(f"    note: {note}")
    if not opts.no_native:
        native_only = argparse.Namespace(**{**vars(opts), "no_verify": True})
        for p in canaries:
            case = attack_case(p, out / p.name, native_only)
            problems = check_control(case)
            failed += bool(problems)
            what = "; ".join(problems) if problems else "the witness is seen"
            print(f"canary  {p.stem:<22}: {'FAIL: ' if problems else 'ok: '}{what}")
    linted = out / "c1_right.c" / "c23.vpr"
    if not opts.no_verify and linted.is_file():
        d = out / "canary_lint"
        prepare_case_dir(d)
        lines = linted.read_text().splitlines(keepends=True)
        brace = next(i for i, line in enumerate(lines) if line.startswith("{"))
        lines.insert(brace + 1, "  inhale true\n")
        (d / "c23.vpr").write_text("".join(lines))
        shutil.copyfile(str(linted) + ".map", d / "c23.vpr.map")
        got = lint_one(d, "c23", d / "c23.vpr", opts)
        ok = got.startswith("REFUSED")
        failed += not ok
        canaries.append(d)
        print(f"canary  {'lint':<22}: {'ok: an inhale without a reason is refused' if ok else 'FAIL: ' + got}")
    parts = ("native only" if opts.no_verify else "verify only" if opts.no_native else "verify and native")
    print(f"self-check ({parts}): {len(controls)} controls, {0 if opts.no_native else len(canaries)} canaries, "
          f"{failed} failed; files under {out}")
    return 1 if failed else 0


# ---------------------------------------------------------------------------

def add_options(parser: argparse.ArgumentParser) -> None:
    parser.add_argument("--out", help="directory of the case directories")
    parser.add_argument("--modes", default="c23,c++20")
    parser.add_argument("--no-verify", action="store_true")
    parser.add_argument("--no-native", action="store_true")
    parser.add_argument("--jobs", type=int, help="programs at once (default and at most: S10_RUNS, else 1)")
    parser.add_argument("--timeout", type=int, default=120, help="Silicon's limit in seconds")
    parser.add_argument("--run-timeout", type=int, default=20, help="wall limit of one native run")
    parser.add_argument("--verify-options", default="")
    parser.add_argument("--msan", action="store_true", help="also MemorySanitizer and LeakSanitizer in Docker")
    # for the bench's own development only: another binary, another memrun ("" for none)
    parser.add_argument("--cerastes", help=argparse.SUPPRESS)
    parser.add_argument("--memrun", help=argparse.SUPPRESS)


def finish_options(parser: argparse.ArgumentParser, opts) -> None:
    opts.modes = opts.modes.split(",")
    if not opts.modes or any(m not in MODES for m in opts.modes):
        parser.error(f"--modes takes {', '.join(MODES)}")
    if opts.no_verify and opts.no_native:
        parser.error("--no-verify with --no-native runs nothing")
    share = os.environ.get("S10_RUNS", "")
    most = int(share) if share.isdigit() and int(share) > 0 else 1
    opts.jobs = most if opts.jobs is None else max(1, min(opts.jobs, most))
    opts.verify_args = shlex.split(opts.verify_options)
    override = opts.cerastes is not None or opts.memrun is not None
    opts.memrun = [str(S / "tools" / "memrun")] if opts.memrun is None else shlex.split(opts.memrun)
    opts.cerastes = opts.cerastes or str(FROZEN / "cerastes")
    if override:
        print("NOTE: the binary under test or memrun is overridden: not an evaluation run", file=sys.stderr)
    if not opts.no_verify:
        missing = []
        if not override and not (FROZEN / "README").is_file():
            missing.append(f"the frozen build is not ready (no {FROZEN / 'README'})")
        if not Path(opts.cerastes).is_file():
            missing.append(f"no {opts.cerastes}")
        if opts.memrun and not Path(opts.memrun[0]).is_file():
            missing.append(f"no {opts.memrun[0]}")
        if opts.memrun and not os.environ.get("S10_SHARE"):
            missing.append("S10_SHARE is not set (and S10_RUNS): name your share")
        if missing:
            print("bench: not ready: " + "; ".join(missing), file=sys.stderr)
            raise SystemExit(2)
    signal.signal(signal.SIGTERM, _stop_all)
    signal.signal(signal.SIGHUP, _stop_all)
    signal.signal(signal.SIGINT, _stop_all)


def join_verify_options(argv: list) -> list:
    """`--verify-options "--strict-init"`: argparse would read a value that starts with `-` as an option."""
    out = []
    args = iter(argv)
    for a in args:
        out.append(f"{a}={next(args, '')}" if a == "--verify-options" else a)
    return out


def main(argv: "list | None" = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--self-check", action="store_true")
    add_options(parser)
    opts = parser.parse_args(join_verify_options(sys.argv[1:] if argv is None else argv))
    finish_options(parser, opts)
    if opts.self_check:
        if opts.files:
            parser.error("--self-check takes no file")
        return self_check(opts)
    if not opts.files:
        parser.error("no file")
    for f in opts.files:
        if not f.is_file() or f.suffix not in (".c", ".cpp"):
            parser.error(f"{f}: not a .c or .cpp file")
        if f.suffix == ".cpp" and not opts.no_verify and "c++20" not in opts.modes:
            parser.error(f"{f}: a .cpp file is verified in c++20 only")
    bad = False
    with concurrent.futures.ThreadPoolExecutor(max_workers=opts.jobs) as pool:
        for case in pool.map(lambda pair: attack_case(pair[0], pair[1], opts),
                             zip(opts.files, case_dirs(opts.files, opts.out))):
            print(report(case), flush=True)
            bad = bad or case.failed_tool()
    return 3 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
