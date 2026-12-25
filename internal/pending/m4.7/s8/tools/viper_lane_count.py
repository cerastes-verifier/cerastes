# The mutation lane of Part L (test-mutator-d): scripts/viper_mutate.py's own mutants and Silicon runs, restricted to Part L's rows, plus two amount mutants of its own.
# Judged as the harness judges: the errors are the DISTINCT (category, line, message) the map gives (the driver prints rows of one text once), counted per (category, line);
# viper_mutate.py itself compares sets of (category, line), which cannot see one of two errors at a line go.
import collections, concurrent.futures, json, re, subprocess, sys, time
from pathlib import Path

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8")
W = S / "l1t-wt"
sys.path.insert(0, str(W / "scripts"))
import viper_mutate as vm  # noqa: E402
import lint_mutate as lm  # noqa: E402

KINDS = [
    ("counted", re.compile(r"^\s*assert \(\(.* != .*\) \|\| \(.* == null\)\) && \(perm\(")),
    ("weak-pair", re.compile(r"^\s*assert \([^()]* != [^()]*\) \|\| \([^()]* == null\)\s*$")),
    ("separation", re.compile(r"^\s*assert \(.* != null\) ==> \(lvloc\(block_of\(")),
    ("leak-bound", re.compile(r"^\s*assert perm\(P_.*\) <= \(\(.*\) \? \(2 \* write\) : write\)")),
]
TERNARY = re.compile(r"\(\([^?]*\) \? \(2 \* write\) : write\)")


def kind_of(line):
    return next((k for k, r in KINDS if r.match(line)), None)


def wait_for_room():
    while True:
        r = subprocess.run(["pgrep", "-c", "java"], capture_output=True, text=True)
        if int(r.stdout.strip() or 0) < 19:
            return
        time.sleep(10)


def errors_of(run, rowmap):
    got = set()
    for e in run.errors:
        hits = rowmap.get((e.line, vm.viper_id_of(e.message)))
        if not hits:
            got.add(("unmapped", 0, e.message[:80]))
            continue
        got.update(hits)
    return got


def count(errs):
    return collections.Counter((c, n) for c, n, _m in errs)


def show(c):
    return ", ".join(f"{cat}@L{n}x{k}" for (cat, n), k in sorted(c.items())) or "none"


def main():
    jobs, deadline = int(sys.argv[1]), float(sys.argv[2])
    out = open(sys.argv[3], "a")
    env = vm.silicon_env()
    work = S / "test-mutator-d/work"
    work.mkdir(exist_ok=True)
    tasks = []
    for name in sys.argv[4:]:
        test = W / name
        case = vm.load_case(test, S / "test-mutator-d/vpr")
        if isinstance(case, str):
            print("skipped", name, case)
            continue
        exp = collections.Counter((e.category, e.line) for e in vm.rt.read_header(test).errors)
        rowmap = collections.defaultdict(set)
        for raw in case.map_text.split("\n"):
            f = raw.split("\t")
            if len(f) >= 7:
                rowmap[(int(f[0]), f[1].partition("[")[0])].add((f[2], int(f[4]), f[6]))
        lines_wanted = {n for _c, n in exp}
        targets = [n for n in vm.check_rows(case.lines, case.rows, {(case.test, n) for n in lines_wanted}, case.test) if kind_of(case.lines[n - 1])]
        if not targets:
            continue
        muts = vm.generate(case.lines, targets, frozenset({"assert-dropped", "conjunct-dropped", "guard-true", "bound-widened"}))
        for n in targets:
            line = case.lines[n - 1]
            k = kind_of(line)
            if k in ("counted", "leak-bound"):
                new = TERNARY.sub("write" if k == "counted" else "(2 * write)", line)
                assert new != line
                muts.append(lm.Mutant("amount-one-unit" if k == "counted" else "amount-two-units", n, f"line {n}: the two-unit amount replaced", edits={n: new}))
        tasks.append((case, exp, rowmap, muts))
    total = sum(len(t[3]) for t in tasks)
    print(f"{len(tasks)} tests, {total} mutants", flush=True)

    def one(case, exp, rowmap, basecount, i, mut):
        if time.time() > deadline:
            return {"test": case.test, "cls": mut.cls, "line": mut.line, "row": kind_of(case.lines[mut.line - 1]), "verdict": "not run"}
        if mut is None:
            path = work / f"{Path(case.test).stem}.base.vpr"
            path.write_text("\n".join(case.lines))
            wait_for_room()
            run = vm.run_silicon(path, env, jvm_opts=vm.JVM_OPTS)
            path.unlink()
            got = count(errors_of(run, rowmap))
            return {"test": case.test, "cls": "base", "line": 0, "row": "base", "verdict": "base ok" if got == exp else "base differs",
                    "detail": "" if got == exp else f"{show(got)} != {show(exp)} {run.problem}", "wall": round(run.wall, 1)}
        text, _ = lm.apply(case.lines, case.map_text, mut)
        path = work / f"{Path(case.test).stem}.m{i}.vpr"
        path.write_text(text)
        wait_for_room()
        run = vm.run_silicon(path, env, jvm_opts=None if "--plain" in sys.argv else vm.JVM_OPTS)
        path.unlink()
        if run.problem and not run.errors:
            verdict, detail = "invalid", run.problem
        else:
            got = count(errors_of(run, rowmap))
            if got == basecount:
                verdict, detail = "survivor", ""
            else:
                verdict, detail = "killed", "verifies" if not got else f"{show(basecount)} -> {show(got)}"
        return {"test": case.test, "cls": mut.cls, "line": mut.line, "row": kind_of(case.lines[mut.line - 1]), "text": case.lines[mut.line - 1].strip(),
                "desc": mut.desc, "verdict": verdict, "detail": detail, "wall": round(run.wall, 1)}

    done = set()
    for raw in (S / "test-mutator-d/lane.first.jsonl").read_text().split("\n"):
        if raw:
            r = json.loads(raw)
            done.add((r["test"], r["cls"], r["line"], r.get("text", "")))
    # the tests written or meant to kill each kind of row come first, then everything else
    designed = {"leak-bound": ("leak_bound_", "append_places_extra_unit"), "separation": ("places_apart_", "places_retie_"),
                "counted": ("return_one_unit", "append_places_one_unit", "destroy_both_one_unit", "rec_pair_two_nulls_one", "seq_pair_call"),
                "weak-pair": ("held_one", "same_pointer")}

    def priority(case, m):
        kind = kind_of(case.lines[m.line - 1])
        mine = any(x in case.test for x in designed[kind])
        rank = {"assert-dropped": 0, "amount-one-unit": 1, "amount-two-units": 1, "bound-widened": 3, "guard-true": 3, "conjunct-dropped": 2}[m.cls]
        if m.cls == "conjunct-dropped" and "the first" in m.desc:
            rank = 4
        return (0 if mine else 1, rank)

    queue = []
    for case, exp, rowmap, muts in tasks:
        for i, m in enumerate(muts):
            if (case.test, m.cls, m.line, case.lines[m.line - 1].strip()) not in done:
                queue.append((priority(case, m), case.test, i, case, exp, rowmap, m))
        # the unmutated file, so that a count that differs from the header's is seen
        first = min((priority(case, m) for m in muts), default=(1, 0))
        queue.append(((first[0], -1), case.test, -1, case, exp, rowmap, None))
    queue.sort(key=lambda q: q[:3])
    print(f"{len(queue)} mutants queued", flush=True)
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        futs = [pool.submit(one, case, exp, rowmap, exp, i, m) for _p, _t, i, case, exp, rowmap, m in queue]
        for f in concurrent.futures.as_completed(futs):
            r = f.result()
            out.write(json.dumps(r) + "\n")
            out.flush()
            if r["verdict"] != "not run":
                print(r["verdict"], r["row"], r["cls"], r["line"], Path(r["test"]).stem, r.get("detail", ""), flush=True)


if __name__ == "__main__":
    vm.rt.install_stop_handlers()
    main()
