#!/usr/bin/env python3
"""Parallel copy of session 1's mutate_a.py (lane A's mutation run), for S16 session 2.

usage: mutate_p.py five|run1|run2
five: rerun five finished group-1 mutants of session 1 and compare kind and detail.
run1: group 1 (roles; a role has at most one mutant in flight and stops at its first kill).  run2: group 2.
Results are appended to mut-g<n>.jsonl in this directory (g1 starts as a copy of session 1's), under a lock.
The number of workers is read from the file `jobs` in this directory before each dispatch (0..6); a file `stop` ends the
dispatch after the runs in flight.  The inputs (mut-vpr, mut-vpr-base, mf-all.txt) are session 1's, read only."""
import collections
import concurrent.futures
import dataclasses
import json
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
S1 = HERE.parents[1] / "s1"
ORIG = S1 / "test-mutator-a2" / "mutate_a.py"
ns = {"__file__": str(ORIG), "__name__": "mutate_a"}
exec(compile(ORIG.read_text().replace("\nmain()\n", "\n"), str(ORIG), "exec"), ns)
vm, rt, lm = ns["vm"], ns["rt"], ns["lm"]
vm.run_silicon = ns["_run"]  # no flock of session 1's slot: the workers here are the limit
cases, role, CLASSES, PRIO_TEST = ns["cases"], ns["role"], ns["CLASSES"], ns["PRIO_TEST"]
WORK = HERE / "work"
LOCK = threading.Lock()


def jobs():
    try:
        return max(0, min(6, int((HERE / "jobs").read_text())))
    except (OSError, ValueError):
        return 0


def key_of(r):
    return (r["test"], r["cls"], r["line"], r["desc"])


def load(out):
    return [json.loads(l) for l in out.read_text().splitlines()] if out.exists() else []


def put(out, r):
    with LOCK:
        with out.open("a") as h:
            h.write(json.dumps(dataclasses.asdict(r)) + "\n")


def run_text(text, env, name):
    path = WORK / name
    path.write_text(text)
    run = vm.run_silicon(path, env, jvm_opts=vm.JVM_OPTS)
    path.unlink()
    return run


def base_run(case, env, name):
    run = run_text("\n".join(case.lines), env, name)
    mapped, problems = vm.map_errors(run.errors, case.rows)
    ok = not run.problem and not problems and mapped == case.expected
    return vm.Result(case.test, case.mode, "base", 0, "the unmutated Viper", "same" if ok else "invalid", run.cpu, run.wall,
                     "" if ok else f"{run.problem} {problems} {sorted(mapped)} != {sorted(case.expected)}")


def mutant_run(case, mut, env, name):
    text, _map = lm.apply(case.lines, case.map_text, mut)
    run = run_text(text, env, name)
    kind, detail = vm.judge(case.expected, run, case.rows)
    return vm.Result(case.test, case.mode, mut.cls, mut.line, mut.desc, kind, run.cpu, run.wall, detail,
                     case.lines[mut.line - 1].strip())


def units_g1():
    groups = collections.defaultdict(list)
    for case, g1, _g2, _other, _gone in cases():
        for m in vm.generate(case.lines, g1, CLASSES - {"exhale-dropped", "measure-dropped"}):
            groups[(m.cls, case.lines[m.line - 1].split()[0], role(case.lines[m.line - 1]))].append((case, m))

    def prio(key):
        cls, kw, sh = key
        first = 0 if cls == "clause-dropped" or (cls == "assert-dropped" and "forperm" in sh) else 1 if cls == "assert-dropped" else 2
        return (first, cls, kw, sh)

    def rank(inst):
        name = inst[0].test
        return (next((i for i, t in enumerate(PRIO_TEST) if t in name), len(PRIO_TEST)), name, inst[1].line)

    units = []
    for key in sorted(groups, key=prio):
        insts = sorted(groups[key], key=rank)
        if key[0] == "guard-true" and key[1] == "assert":
            insts = insts[:2]
        units.append(insts)
    return units


def units_g2():
    """group 2: every mutant is its own unit (no role rule)"""
    return [[(case, m)] for case, _g1, g2, _other, _gone in cases() for m in vm.generate(case.lines, g2, CLASSES)]


def dispatch(units, out, env):
    done = {key_of(r): r["kind"] for r in load(out)}
    queue = []
    for insts in units:
        kinds = [done.get((c.test, m.cls, m.line, m.desc)) for c, m in insts]
        if any(k in ("lost", "verified", "new") for k in kinds):
            continue
        rest = collections.deque((c, m) for c, m in insts if (c.test, m.cls, m.line, m.desc) not in done)
        if rest:
            queue.append(rest)
    print(f"open units {len(queue)}, mutants at most {sum(map(len, queue))}", flush=True)
    based = {}  # test -> "running" | "ok": this session's own base run of each file, before its first mutant
    busy = set()  # units with a mutant in flight
    flying = {}
    n = 0
    bad = False
    t0 = time.monotonic()
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as pool:
        while True:
            stop = bad or (HERE / "stop").exists()
            if not stop:
                for ui, unit in enumerate(queue):
                    if len(flying) >= jobs():
                        break
                    if ui in busy or not unit:
                        continue
                    case, mut = unit[0]
                    state = based.get(case.test)
                    if state == "running":
                        continue
                    n += 1
                    if state is None:
                        based[case.test] = "running"
                        flying[pool.submit(base_run, case, env, f"b{n}.vpr")] = ("base", case.test)
                    else:
                        unit.popleft()
                        busy.add(ui)
                        flying[pool.submit(mutant_run, case, mut, env, f"m{n}.vpr")] = ("mut", ui)
            if not flying:
                if stop or not any(queue):
                    break
                time.sleep(2)
                continue
            finished, _ = concurrent.futures.wait(flying, timeout=2, return_when=concurrent.futures.FIRST_COMPLETED)
            for f in finished:
                what, ref = flying.pop(f)
                r = f.result()
                put(out, r)
                if what == "base":
                    based[ref] = "ok"
                    print(f"base {Path(r.test).stem}: {r.kind} {r.wall:.0f}s {r.detail}", flush=True)
                    if r.kind != "same":
                        bad = True
                        print("STOP: a base run differs", flush=True)
                    continue
                busy.discard(ref)
                if r.kind in ("lost", "verified", "new"):
                    queue[ref].clear()
                left = sum(1 for u in queue if u)
                print(f"{Path(r.test).stem} L{r.line} {r.cls}: {r.kind} {r.wall:.0f}s [open {left}, {time.monotonic() - t0:.0f}s]", flush=True)
    print("done" if not any(queue) and not bad else "stopped", flush=True)


def five(env):
    old = [r for r in load(S1 / "test-mutator-a2" / "mut-g1.jsonl") if r["cls"] != "base"]
    lost = [r for r in old if r["kind"] != "same"]
    same = [r for r in old if r["kind"] == "same"]
    pick = [lost[0], lost[len(lost) // 2], same[0], same[len(same) // 2], same[-1]]
    by_test = {c[0].test: c for c in cases()}

    def one(i_r):
        i, r = i_r
        case, g1, *_ = by_test[r["test"]]
        muts = [m for m in vm.generate(case.lines, g1, CLASSES) if (m.cls, m.line, m.desc) == (r["cls"], r["line"], r["desc"])]
        assert len(muts) == 1, ("mutant not regenerated", r)
        assert case.lines[r["line"] - 1].strip() == r["row"], ("row text differs", r)
        new = mutant_run(case, muts[0], env, f"f{i}.vpr")
        ok = (new.kind, new.detail) == (r["kind"], r["detail"])
        print(f"{'AGREES' if ok else 'DIFFERS'} {Path(r['test']).stem} L{r['line']} {r['cls']}: s1 {r['kind']} {r['detail']!r}; here "
              f"{new.kind} {new.detail!r} {new.wall:.0f}s", flush=True)
        return ok

    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, jobs())) as pool:
        res = list(pool.map(one, enumerate(pick)))
    print(f"five: {sum(res)}/5 agree")


def main():
    what = sys.argv[1]
    rt.install_stop_handlers()
    WORK.mkdir(exist_ok=True)
    env = vm.silicon_env()
    if what == "five":
        five(env)
        return
    out = HERE / ("mut-g1.jsonl" if what == "run1" else "mut-g2.jsonl")
    if what == "run1" and not out.exists():
        out.write_text((S1 / "test-mutator-a2" / "mut-g1.jsonl").read_text())
    dispatch(units_g1() if what == "run1" else units_g2(), out, env)


main()
