#!/usr/bin/env python3
"""scripts/mutate.py over the doc examples, the mask positives and (where asked) tests/memory, on clang4 (M4.8 session 2;
questions 10, 49, 2212), resumable.  The generator, the outcomes and the buckets are mutate.py's; this file only schedules.

Lane (this file's directory, /work/mutate in the container): `tree/` (HEAD's scripts, tests, doc; scripts/mutate.py with the
marker mutants), `bin/` (a frozen cerastes and cerastes-fe), `env.sh` (the lane's build/env.sh with CERASTES_VERIFY and
CERASTES_FE pointing at bin/).  /work/cerastes (the lane clone, read-only) gives Silicon, Z3 and the headers.

Sets, in this order: doc, mask, memory.  `memory` runs only if the file `run-memory` stands in the lane.
Jobs: the file `jobs` if present; else by the mutation run's schedule (4 from 05:00 to 21:00 UTC unless the day is in
`open-days`; else up to NIGHT less the other load; 4 when the host has under 40 GB available).

Results: `out/<test, / as __>.jsonl`, one line per finished verifier run {mutant (null: the original), mode, outcome,
detail, secs}.  A finished run is never run again, except one a signal ended (a memory kill).  A time limit is a tool
failure ("not measured") or, for a mask constant, `undecided`: never a kill, never a survivor.  A test whose original does
not verify is not mutated (listed).  `progress.txt` is rewritten every 30 s; `report.txt` at the end (`--report`: now).

  mutate_run.py                     the run
  mutate_run.py --sample N          N mutant runs of each set, drawn uniformly (seed 7), into sample.jsonl; starts no new run
                                    after --deadline seconds; prints mean times and the projected slot-hours per set
  mutate_run.py --report            the report from out/
"""

import argparse
import concurrent.futures
import datetime
import json
import os
import random
import shutil
import sys
import tempfile
import threading
import time
from pathlib import Path

LANE = Path(__file__).resolve().parent
TREE = LANE / "tree"
sys.path.insert(0, str(TREE / "scripts"))
import mutate as mu  # noqa: E402
import run_tests as rt  # noqa: E402

NIGHT = 64
LOAD_CEILING = 140
SETS = ("doc", "mask", "memory")
OUT = LANE / "out"
TMP = LANE / "tmp"
LOCK = threading.Lock()


class Gate:
    """At most limit verifier runs at once (the mutation run's schedule)."""

    def __init__(self):
        self.cv = threading.Condition()
        self.active = 0
        self.limit = 4

    def refresh(self):
        try:
            n = int((LANE / "jobs").read_text().strip())
        except (OSError, ValueError):
            now = datetime.datetime.now(datetime.timezone.utc)
            days = LANE / "open-days"
            is_open = days.exists() and f"{now:%Y-%m-%d}" in days.read_text().split()
            if 5 <= now.hour < 21 and not is_open:
                n = 4
            else:
                load = float(Path("/proc/loadavg").read_text().split()[0])
                n = max(4, min(NIGHT, int(LOAD_CEILING - max(0.0, load - self.active))))
        mem = {line.split(":")[0]: int(line.split()[1]) for line in Path("/proc/meminfo").read_text().splitlines()}
        if mem["MemAvailable"] < 40 * 1024 * 1024:
            n = 4
        with self.cv:
            self.limit = max(0, n)
            self.cv.notify_all()

    def __enter__(self):
        with self.cv:
            while self.active >= self.limit:
                self.cv.wait(5)
            self.active += 1

    def __exit__(self, *exc):
        with self.cv:
            self.active -= 1
            self.cv.notify_all()


GATE = Gate()
STATE = {s: {"tests": 0, "done_tests": 0, "runs": 0, "done_runs": 0, "base_failed": 0} for s in SETS}
COUNTS = {}


def slug(path):
    return mu.display_path(path).replace("/", "__")


def load_sets(wanted):
    """{set: [Subject]} and the generation problems (a test with a body that has no target is still mutated elsewhere)."""
    paths = {"doc": [str(TREE / "doc/modules/ROOT/examples")],
             "mask": sorted(str(p) for p in (TREE / "tests/scalar").glob("*mask*.c")),
             "memory": [str(TREE / "tests/memory")]}
    env = rt.load_env()
    sets, problems = {}, []
    for name in wanted:
        subjects, found = mu.generate(mu.select(paths[name]))
        subjects, skipped = mu.split_by_library(subjects, env)
        problems += found + [f"SKIP {mu.display_path(s.path)}: {why}" for s, why in skipped]
        sets[name] = subjects
    return sets, problems, env


def read_results(subject):
    """{(mutant id or None, mode): record} of the finished runs; a run that a signal ended is not finished."""
    at = OUT / f"{slug(subject.path)}.jsonl"
    done = {}
    if at.exists():
        for line in at.read_text().splitlines():
            try:
                rec = json.loads(line)
            except ValueError:
                continue  # a line cut by a stop: the run is made again
            if rec["outcome"] == mu.FAILED and "signal" in rec["detail"]:
                continue
            done[(rec["mutant"], rec["mode"])] = rec
    return done


def verify(env, subject, mutant, mode):
    """One run of mutate.py's kind: the outcome as mutate.run_all judges it, and its wall time."""
    with GATE:
        d = Path(tempfile.mkdtemp(dir=TMP))
        try:
            f = d / subject.path.name
            rt.write_exact(f, subject.source if mutant is None else mutant.apply(subject.source))
            t0 = time.monotonic()
            run = mu.run_verifier(env, f, mode, subject.path.parent,
                                  *([subject.verify_options] if subject.verify_options else []))
            secs = time.monotonic() - t0
        finally:
            shutil.rmtree(d, ignore_errors=True)
    outcome, detail = mu.status_of(run)
    if outcome == mu.FAILED and mutant is not None and mutant.id in subject.masks and mu.timed_out(run):
        outcome = mu.UNDECIDED
    return {"mutant": None if mutant is None else mutant.id, "mode": mode, "outcome": outcome, "detail": detail,
            "secs": round(secs, 1)}


def record(subject, rec):
    with LOCK:
        with (OUT / f"{slug(subject.path)}.jsonl").open("a") as f:
            f.write(json.dumps(rec) + "\n")


def base_outcome(rec):
    """The original's: `verified` is what mutate.py calls SURVIVED."""
    return rec["outcome"] == mu.SURVIVED


def run_set(name, subjects, env, pool):
    st = STATE[name]
    st["tests"] = len(subjects)
    st["runs"] = sum(len(s.modes) * (1 + len(s.mutants)) for s in subjects)

    def one(item):
        subject, mutant, mode = item
        done = verify(env, subject, mutant, mode)
        record(subject, done)
        with LOCK:
            st["done_runs"] += 1
            if mutant is not None:
                COUNTS[done["outcome"]] = COUNTS.get(done["outcome"], 0) + 1
        return done

    finished = {s.path: read_results(s) for s in subjects}
    st["done_runs"] = sum(len(v) for v in finished.values())
    with LOCK:
        for v in finished.values():
            for (mid, _mode), rec in v.items():
                if mid is not None:
                    COUNTS[rec["outcome"]] = COUNTS.get(rec["outcome"], 0) + 1
    # the originals first; a test's mutants start as soon as its last original has verified
    left = {s.path: {m for m in s.modes if (None, m) not in finished[s.path]} for s in subjects}
    futures = {}
    ready = []

    def bases_done(s):
        recs = [finished[s.path].get((None, m)) for m in s.modes]
        if all(base_outcome(r) for r in recs):
            todo = [(s, m, mode) for m in s.mutants for mode in s.modes if (m.id, mode) not in finished[s.path]]
            for item in todo:
                futures[pool.submit(one, item)] = item
        else:
            st["base_failed"] += 1

    for s in subjects:
        if not left[s.path]:
            ready.append(s)
        for m in sorted(left[s.path]):
            futures[pool.submit(one, (s, None, m))] = (s, None, m)
    for s in ready:
        bases_done(s)
    while futures:
        done, _ = concurrent.futures.wait(futures, timeout=30, return_when=concurrent.futures.FIRST_COMPLETED)
        for fut in done:
            subject, mutant, mode = futures.pop(fut)
            rec = fut.result()
            if mutant is None:
                finished[subject.path][(None, mode)] = rec
                left[subject.path].discard(mode)
                if not left[subject.path]:
                    bases_done(subject)


def write_progress():
    with LOCK:
        lines = [f"time {datetime.datetime.now(datetime.timezone.utc):%Y-%m-%dT%H:%M:%SZ}  limit {GATE.limit}  "
                 f"active {GATE.active}"]
        lines += [f"{n}: tests {s['tests']}  runs {s['done_runs']}/{s['runs']} (originals and mutants)  "
                  f"tests whose original does not verify {s['base_failed']}" for n, s in STATE.items() if s["tests"]]
        lines.append("  ".join(f"{k} {v}" for k, v in sorted(COUNTS.items())) or "no mutant run yet")
    (LANE / "progress.txt.tmp").write_text("\n".join(lines) + "\n")
    os.replace(LANE / "progress.txt.tmp", LANE / "progress.txt")


def monitor(stop):
    while not stop.wait(30):
        GATE.refresh()
        write_progress()


def report(sets, problems):
    """mutate.py's report over the finished runs of every set, with what is unfinished listed as not measured."""
    eq = mu.read_equivalents(TREE / mu.EQUIVALENT_FILE)
    out = []
    for name, subjects in sets.items():
        outcomes, safe, baseline, unfinished, failures, unkilled = {}, set(), [], [], [], []
        total = 0
        for s in subjects:
            recs = read_results(s)
            total += len(s.mutants)
            safe |= set(s.safe)
            bases = [recs.get((None, m)) for m in s.modes]
            if any(r is None for r in bases):
                unfinished.append(f"{mu.display_path(s.path)}: original not run")
                continue
            if not all(base_outcome(r) for r in bases):
                baseline += [f"{mu.display_path(s.path)} [{r['mode']}]: {r['outcome']} {r['detail']}" for r in bases
                             if not base_outcome(r)]
                continue
            mine = []
            for m in s.mutants:
                per = [recs.get((m.id, mode)) for mode in s.modes]
                if any(r is None for r in per):
                    unfinished.append(f"{m.id}: not run")
                    continue
                failures += [f"{m.id} [{r['mode']}]: {r['detail']}" for r in per if r["outcome"] == mu.FAILED]
                outcomes[m.id] = mu.combine([r["outcome"] for r in per])
                mine.append(outcomes[m.id])
            if len(mine) == len(s.mutants) and s.mutants and mu.KILLED not in mine:
                unkilled.append(f"NO KILLED MUTANT {mu.display_path(s.path)}: of {len(mine)} mutants "
                                f"{mine.count(mu.SURVIVED)} survived and {mine.count(mu.STILLBORN)} were stillborn")
        survivors = sorted(m for m, o in outcomes.items() if o == mu.SURVIVED)
        unexplained = [m for m in survivors if m not in eq.entries and m not in safe]
        counts = {k: list(outcomes.values()).count(k)
                  for k in (mu.KILLED, mu.SURVIVED, mu.STILLBORN, mu.FAILED, mu.UNDECIDED)}
        files = {mu.display_path(s.path) for s in subjects}
        out.append(f"== {name}: {len(subjects)} tests, {total} mutants, {len(outcomes)} judged: {counts[mu.KILLED]} killed, "
                   f"{sum(1 for m in survivors if m in eq.entries and m not in safe)} equivalent (reviewed), "
                   f"{sum(1 for m in survivors if m in safe)} safe-direction, {len(unexplained)} unexplained survivors, "
                   f"{counts[mu.STILLBORN]} stillborn, {counts[mu.FAILED]} tool failures, {counts[mu.UNDECIDED]} undecided, "
                   f"{len(unfinished)} not run")
        out += ["BASELINE " + x for x in baseline] + ["TOOL FAILURE " + x for x in failures]
        out += ["SURVIVED " + m for m in unexplained]
        out += [x for x in mu.check_equivalents(eq, {m.id for s in subjects for m in s.mutants}, outcomes, safe, files)
                if not unfinished]
        out += unkilled + ["UNDECIDED " + m for m, o in sorted(outcomes.items()) if o == mu.UNDECIDED]
        out += ["NOT RUN " + x for x in unfinished]
    out += ["== generation problems (a body with no target; the file's other mutants are run)"] + problems
    return "\n".join(out) + "\n"


def sample(sets, env, n, deadline, jobs):
    rng = random.Random(7)
    work = []
    total = {}
    for name, subjects in sets.items():
        runs = [(s, m, mode) for s in subjects for m in s.mutants for mode in s.modes]
        total[name] = (len(runs), sum(len(s.modes) for s in subjects))
        work += [(i, name, item) for i, item in enumerate(rng.sample(runs, min(n, len(runs))))]
    work.sort(key=lambda w: (w[0], w[1]))  # the sets in turn: a deadline cuts them alike
    GATE.limit = jobs
    start = time.monotonic()
    got = {name: [] for name in sets}

    def one(w):
        _i, name, (subject, mutant, mode) = w
        if time.monotonic() - start > deadline:
            return
        rec = verify(env, subject, mutant, mode)
        with LOCK:
            got[name].append(rec)
            with (LANE / "sample.jsonl").open("a") as f:
                f.write(json.dumps({"set": name, **rec}) + "\n")

    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        list(pool.map(one, work))
    for name, recs in got.items():
        secs = sorted(r["secs"] for r in recs)
        kinds = {}
        for r in recs:
            kinds[r["outcome"]] = kinds.get(r["outcome"], 0) + 1
        mean = sum(secs) / len(secs) if secs else 0.0
        runs, bases = total[name]
        print(f"{name}: sampled {len(secs)}  mean {mean:.1f} s  median {secs[len(secs) // 2] if secs else 0} s  "
              f"max {secs[-1] if secs else 0} s  {kinds}  mutant runs {runs} + originals {bases}: "
              f"{mean * (runs + bases) / 3600:.0f} slot-hours", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--sample", type=int, default=0)
    parser.add_argument("--deadline", type=float, default=480.0)
    parser.add_argument("--jobs", type=int, default=4, help="for --sample")
    parser.add_argument("--report", action="store_true")
    args = parser.parse_args()
    rt.ENV_SH = LANE / "env.sh"
    OUT.mkdir(exist_ok=True)
    TMP.mkdir(exist_ok=True)
    wanted = SETS if args.sample or (LANE / "run-memory").exists() else SETS[:2]
    sets, problems, env = load_sets(wanted)
    rt.require(env, "CERASTES_VERIFY")
    if args.report:
        print(report(sets, problems), end="")
        return 0
    if args.sample:
        sample(sets, env, args.sample, args.deadline, args.jobs)
        return 0
    stop = threading.Event()
    GATE.refresh()
    threading.Thread(target=monitor, args=(stop,), daemon=True).start()
    try:
        with concurrent.futures.ThreadPoolExecutor(max_workers=NIGHT) as pool:
            for name, subjects in sets.items():
                run_set(name, subjects, env, pool)
    finally:
        stop.set()
        write_progress()
    (LANE / "report.txt").write_text(report(sets, problems))
    with (LANE / "progress.txt").open("a") as f:
        f.write("DONE" + ("" if (LANE / "run-memory").exists() else " (tests/memory not run: no file run-memory)") + "\n")
    return 0


if __name__ == "__main__":
    rt.install_stop_handlers()
    sys.exit(main())
