#!/usr/bin/env python3
"""stage2.py: lane F stage 2 (question 1707 (a)).  Every test run that reaches Silicon, twice, back to back in one worker:
`today` (frozen/head, the harness's own `.vpr` command) and `flag` (frozen/head-measure with
CERASTES_MEASURE_SILICON=--exhaleMode=2, and `--exhaleMode=2` for every `.vpr`).  The harness is scripts/run_tests.py of this
checkout: its discovery, headers, limits, exclusions and judgement, imported and not changed on disk.

  stage2.py --out DIR --part main|long|libcxx|vir [-j N] [--round N] [--list FILE] [--sample N] [--flag OPTION]

Resumable: DIR/results.jsonl gets one line per (part, round, test) when BOTH settings of it have ended; a second start skips those.
`touch DIR/stop` (or --deadline) ends it gracefully (no new test starts; what runs ends and is recorded).  A killed container loses only the
tests that were running.  --list FILE: only the tests named there (repository paths).  Tests are taken in the order of the
SHA-1 of their path, so that what is done at any time is an unbiased sample of the part."""
import argparse
import concurrent.futures
import dataclasses
import hashlib
import json
import os
import re
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import run_tests as rt  # noqa: E402

SETTINGS = ("today", "flag")
TLS = threading.local()
LOCK = threading.Lock()

_vpr_path = rt.vpr_path
_exhale = rt.silicon_exhale_args
_run_in_group = rt.run_in_group


def vpr_path(path, mode):
    """build/stage2/vpr/<setting>/... instead of build/vpr, so that the two runs of a test cannot meet."""
    return TLS.vprdir / _vpr_path(path, mode).relative_to(rt.VPR_DIR)


def silicon_exhale_args(path):
    return [TLS.flag] if TLS.flag else _exhale(path)


def run_in_group(*args, **kwargs):
    try:
        proc = _run_in_group(*args, **kwargs)
    except subprocess.TimeoutExpired:
        TLS.rcs.append("harness-timeout")
        raise
    TLS.rcs.append(proc.returncode)
    return proc


rt.vpr_path = vpr_path
rt.silicon_exhale_args = silicon_exhale_args
rt.run_in_group = run_in_group


def oom_kills():
    try:
        for line in Path("/sys/fs/cgroup/memory.events").read_text().splitlines():
            if line.startswith("oom_kill "):
                return int(line.split()[1])
    except OSError:
        pass
    return 0


def settings_env(base, flag):
    today, measured = dict(base), dict(base)
    today["CERASTES_VERIFY"] = str(ROOT / "frozen/head/cerastes")
    today.pop("CERASTES_MEASURE_SILICON", None)
    measured["CERASTES_VERIFY"] = str(ROOT / "frozen/head-measure/cerastes")
    measured["CERASTES_MEASURE_SILICON"] = flag
    return {"today": today, "flag": measured}


def select(part, env, out):
    """[(path, expectation)] of the part: the tests of it that reach Silicon."""
    if part == "vir":
        cases = out / "vir-cases"
        if not any(cases.glob("*.vpr")):
            cases.mkdir(parents=True, exist_ok=True)
            subprocess.run([str(ROOT / "frozen/head/cerastes-vir-selftest"), str(cases)], check=True, cwd=ROOT,
                           stdout=subprocess.DEVNULL)
        files = rt.discover([str(cases)]).tests
    else:
        files = rt.discover(["tests/long"] if part == "long" else rt.default_paths()).tests
    chosen = []
    for f in files:
        exp = rt.read_header(f)
        if not isinstance(exp, rt.Expectation):
            sys.exit(f"stage2.py: {rt.rel(f)}: bad header: {exp}")
        if part != "vir" and rt.is_long(f) != (part == "long"):
            continue
        if exp.platform not in (None, rt.HOST_PLATFORM) or not rt.reaches_silicon(f, exp):
            continue
        if part == "libcxx":
            if rt.tied_library(exp) is not None or not rt.in_second_pass(f, exp):
                continue
            exp = dataclasses.replace(exp, modes=["c++20"], all_modes=exp.modes)
        elif rt.unavailable_library(exp, env) is not None:
            continue
        chosen.append((f, exp))
    return chosen


def normalized(text, vprdir):
    """An output as the two settings can be compared: its own Viper directory and Silicon's times out."""
    text = text.replace(rt.rel(vprdir), "VPR").replace(str(vprdir), "VPR")
    return re.sub(r"\b\d+(\.\d+)?( ?ms|s| seconds)\b", "N", text)


def run_setting(setting, path, exp, env, opts, out, flag, exclusions, profile):
    TLS.vprdir = ROOT / "build/stage2/vpr" / setting
    TLS.flag = flag if setting == "flag" else None
    modes = [None] if path.suffix == ".vpr" else exp.modes
    flat, facts = [], []
    for mode in modes:
        TLS.rcs = []
        started = time.monotonic()
        try:
            if mode is None:
                outcomes = rt.run_silicon(path, exp, env, opts.time_scale)
            else:
                outcomes = rt.run_verify(path, dataclasses.replace(exp, modes=[mode]), env, opts)
        except Exception as err:  # recorded and reported, never lost
            outcomes = [rt.Outcome(rt.rel(path), [f"stage2.py: {type(err).__name__}: {err}"])]
        fact = (mode or "vpr", list(TLS.rcs), round(time.monotonic() - started, 2))
        flat += outcomes
        facts += [fact] * len(outcomes)
    judged = rt.apply_exclusions(path, flat, exclusions, profile)  # once over all modes, as the harness does
    facts += [("exclusion", [], 0)] * (len(judged) - len(facts))
    runs = []
    for o, (mode, rcs, seconds) in zip(judged, facts):
        text = normalized(o.output or "", TLS.vprdir)
        runs.append({"mode": mode, "name": o.name, "ok": not o.problems, "label": o.label,
                     "problems": [normalized(p, TLS.vprdir) for p in o.problems],
                     "time_limit": bool(o.time_limit) or any("timed out after" in p or "did not finish within" in p
                                                             for p in o.problems),
                     "rc": rcs, "seconds": seconds,
                     "sig": hashlib.sha1(text.encode("utf-8", "surrogateescape")).hexdigest()[:16], "_text": text})
    # a passing run's Viper is not wanted again
    for mode in modes:
        if mode is not None and all(r["ok"] for r in runs):
            vpr = vpr_path(path, mode)
            for f in (vpr, vpr.with_name(vpr.name + ".map")):
                f.unlink(missing_ok=True)
    return runs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--part", required=True, choices=("main", "long", "libcxx", "vir"))
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("--round", type=int, default=1)
    ap.add_argument("--list")
    ap.add_argument("--sample", type=int, help="only the first N of the part's order (a trial)")
    ap.add_argument("--flag", default="--exhaleMode=2")
    ap.add_argument("--deadline", type=float, help="seconds since the epoch: no new test starts after it")
    a = ap.parse_args()
    rt.install_stop_handlers()
    os.chdir(ROOT)
    out = Path(a.out).resolve()
    (out / "text").mkdir(parents=True, exist_ok=True)
    env = rt.load_env()
    for b in ("head", "head-measure"):
        if not (ROOT / "frozen" / b / "README").is_file():
            sys.exit(f"stage2.py: frozen/{b} has no README: not built")
    profile, exclusions = rt.profile_exclusions()
    if a.part == "libcxx":
        exclusions = []
    opts_proto = dict(library="libc++" if a.part == "libcxx" else rt.default_family(env),
                      second_pass="libc++" if a.part == "libcxx" else None, registry=rt.load_registry(env))
    envs = settings_env(env, a.flag)

    tests = select(a.part, env, out)
    tests.sort(key=lambda t: hashlib.sha1(rt.rel(t[0]).encode()).hexdigest())
    if a.list:
        wanted = set(Path(a.list).read_text().split())
        tests = [t for t in tests if rt.rel(t[0]) in wanted]
    if a.sample:
        tests = tests[:a.sample]
    results = out / "results.jsonl"
    done = set()
    if results.is_file():
        for line in results.read_text().splitlines():
            try:
                r = json.loads(line)
            except ValueError:
                continue  # a line cut by a kill: run it again
            done.add((r["part"], r["round"], r["test"]))
    todo = [t for t in tests if (a.part, a.round, rt.rel(t[0])) not in done]
    print(f"{time.strftime('%FT%TZ', time.gmtime())} part {a.part} round {a.round}: {len(tests)} tests reach Silicon, "
          f"{len(tests) - len(todo)} done before, {len(todo)} to run, -j {a.jobs}, flag {a.flag}, exclusions {len(exclusions)} "
          f"({profile})", flush=True)
    start = time.monotonic()
    count = [0]

    def one(item):
        path, exp = item
        name = rt.rel(path)
        if (out / "stop").exists() or (a.deadline and time.time() >= a.deadline):
            return
        order = list(SETTINGS)
        # which goes first alternates by the path, so that a cold cache favours neither
        if int(hashlib.sha1(name.encode()).hexdigest()[-1], 16) % 2:
            order.reverse()
        before = oom_kills()
        got = {}
        for setting in order:
            opts = rt.RunOptions(**opts_proto)
            got[setting] = run_setting(setting, path, exp, envs[setting], opts, out, a.flag, exclusions, profile)
        differs = [r["sig"] for r in got["today"]] != [r["sig"] for r in got["flag"]]
        bad = any(not r["ok"] for s in SETTINGS for r in got[s])
        for setting in SETTINGS:
            for r in got[setting]:
                text = r.pop("_text")
                if differs or bad:
                    f = out / "text" / f"{name.replace('/', '__')}.{r['mode']}.{setting}.{a.part}{a.round}.txt"
                    f.write_text(text, encoding="utf-8", errors="surrogateescape")
        record = {"part": a.part, "round": a.round, "test": name, "first": order[0], "oom": oom_kills() - before,
                  "end": time.strftime('%FT%TZ', time.gmtime()), "load": round(os.getloadavg()[0], 1), **got}
        with LOCK:
            with open(results, "a", encoding="utf-8") as f:
                f.write(json.dumps(record) + "\n")
            count[0] += 1
            word = {s: "/".join(("TIMEOUT" if r["time_limit"] else "ok" if r["ok"] else "FAIL") + f"({r['seconds']:.0f}s)"
                                for r in got[s]) for s in SETTINGS}
            print(f"{count[0]}/{len(todo)} {name} today={word['today']} flag={word['flag']}"
                  f"{' DIFFERS' if differs else ''}", flush=True)
            if count[0] % 200 == 0:
                spent = time.monotonic() - start
                print(f"-- {time.strftime('%FT%TZ', time.gmtime())} {count[0]}/{len(todo)} after {spent / 60:.0f} min; "
                      f"about {spent / count[0] * (len(todo) - count[0]) / 60:.0f} min left; load {os.getloadavg()[0]:.0f}",
                      flush=True)

    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        list(pool.map(one, todo))
    left = len(todo) - count[0]
    print(f"{time.strftime('%FT%TZ', time.gmtime())} part {a.part} round {a.round} "
          f"{'STOPPED' if left else 'DONE'}: {count[0]} run in {(time.monotonic() - start) / 60:.1f} min, {left} left", flush=True)


if __name__ == "__main__":
    main()
