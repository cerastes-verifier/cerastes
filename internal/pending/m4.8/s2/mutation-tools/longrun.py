#!/usr/bin/env python3
"""The targeted tests/long run (lane M item 2): the mutants of long-targets.tsv at a limit of 1800 s, from run.py's parts (its cache, its gate,
its stop handlers).  It stands beside run.py in the mutation run's folder (/lane in the container) and reads its tree/ and vpr/.

    longrun.py [--dry-run] [--targets long-targets.tsv]

- at most CAP runs at once (run.py's schedule below it); no run is started while the container holds over 75 % of its memory limit;
- a unit (column 6) stops at its first kill: its other mutants are not run;
- out/<slug>.longt.jsonl per test, the tool's result format plus nothing, rewritten whole after every run: a restart repeats only the runs in
  flight (and the cache holds every clean or timed-out run);
- a run that ends by SIGKILL before the limit was killed for memory: it is NOT MEASURED, is not kept, and is run again in a last pass at 4 at once;
- progress: long-progress.txt; not measured: long-not_measured.txt."""
import concurrent.futures
import dataclasses
import json
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'tree' / 'scripts'))
sys.path.insert(1, str(HERE))
import run as lane  # noqa: E402  (run.py: its import sets vm.run_silicon to the cached one)

vm, rt = lane.vm, lane.rt
LIMIT = 1800
CAP = 24


class Gate(lane.Gate):
    def __init__(self):
        super().__init__()
        self.cap = CAP

    def refresh(self):
        super().refresh()
        try:
            mx = int(Path('/sys/fs/cgroup/memory.max').read_text())
            cur = int(Path('/sys/fs/cgroup/memory.current').read_text())
        except (OSError, ValueError):
            mx, cur = 0, 0
        with self.cv:
            self.limit = min(self.limit, self.cap)
            if mx and cur > 0.75 * mx:
                self.limit = min(self.limit, max(1, self.active))
            self.cv.notify_all()


def killed_for_memory(run) -> bool:
    return run.problem is not None and run.problem.startswith('timed out') and run.wall < LIMIT - 5


def is_kill(kind: str) -> bool:
    # the covering classes of long-targets.tsv drop or weaken a row: record 0067 item 20 counts a lost expected error only
    return kind in ('lost', 'verified')


def read_targets(path: Path):
    """test -> (mode, [(class, line, description, unit)])"""
    out: dict[str, tuple[str, list]] = {}
    for line in path.read_text().splitlines():
        test, mode, cls, n, desc, unit = line.split('\t')
        out.setdefault(test, (mode, []))[1].append((cls, int(n), desc, unit))
    return out


def mutants_of(test: str, mode: str, wanted):
    case = lane.load(test)
    if case.mode != mode:
        raise RuntimeError(f'the kept Viper is of mode {case.mode}, the targets of {mode}')
    targets, measures = vm.row_targets(case, lane.CLASSES, 'expected')
    by = {(m.cls, m.line, m.desc): m for m in vm.generate(case.lines, targets, lane.CLASSES, measures=measures, positive=not case.expected)}
    missing = [w for w in wanted if w[:3] not in by]
    if missing:
        raise RuntimeError(f'{len(missing)} targets are no mutant of this tool, first: {missing[0][:3]}')
    return case, [(by[w[:3]], w[3]) for w in wanted]


def main() -> int:
    args = sys.argv[1:]
    dry = '--dry-run' in args
    path = Path(args[args.index('--targets') + 1]) if '--targets' in args else HERE / 'long-targets.tsv'
    targets = read_targets(path)
    total = sum(len(w) for _, w in targets.values())
    if dry:
        for test, (mode, wanted) in targets.items():
            case, muts = mutants_of(test, mode, wanted)
            print(f'{test} {mode}: {len(muts)} mutants found')
        print(f'{len(targets)} tests, {total} mutants; nothing run')
        return 0
    rt.install_stop_handlers()
    env = vm.silicon_env()
    gate = Gate()
    lane.GATE = gate
    lock = threading.Lock()
    killed_units: set[str] = set()
    state = {'run': 0, 'kill': 0, 'survivor': 0, 'not_measured': 0, 'skipped_unit_killed': 0, 'failed': 0, 'pass': 1}
    start = time.time()
    again: dict[str, tuple[str, list]] = {}

    def progress():
        with lock:
            text = (f"{time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())}  pass {state['pass']}  limit {gate.limit}  active {gate.active}  "
                    f"of {total}: run {state['run']}  killed {state['kill']}  survivor {state['survivor']}  not_measured {state['not_measured']}  "
                    f"skipped (unit killed) {state['skipped_unit_killed']}  failed {state['failed']}  hours {(time.time() - start) / 3600:.1f}\n")
            (HERE / 'long-progress.txt').write_text(text)

    def monitor(stop):
        last = 0.0
        while not stop.is_set():
            gate.refresh()
            if time.time() - last >= 30:
                progress()
                last = time.time()
            stop.wait(5)

    def save(out: Path, results: dict):
        tmp = out.with_name(out.name + '.tmp')
        tmp.write_text(''.join(json.dumps(dataclasses.asdict(r)) + '\n' for r in results.values()))
        tmp.rename(out)

    def one_test(item):
        test, (mode, wanted) = item
        out = HERE / 'out' / f'{lane.slug(test)}.longt.jsonl'
        results = {(r.cls, r.line, r.desc): r for r in (vm.load_results(out) if out.exists() else [])}
        try:
            case, muts = mutants_of(test, mode, wanted)
            work = HERE / 'tmp' / 'longt' / lane.slug(test)
            work.mkdir(parents=True, exist_ok=True)
            base_path = work / 'base.vpr'
            base_path.write_text('\n'.join(case.lines))
            base = lane.cached_run(base_path, env, LIMIT)
            mapped, problems = vm.map_errors(base.errors, case.rows)
            if base.problem or problems or mapped != vm.Counts(case.expected):
                if killed_for_memory(base):
                    with lock:
                        again[test] = (mode, wanted)
                    return
                why = base.problem or '; '.join(problems) or f'base {sorted(mapped.elements())} != expected'
                lane.note('long-not_measured.txt', f'{test}\tbase\t{why[:200]}\tits {len(wanted)} mutants are not run')
                with lock:
                    state['not_measured'] += len(wanted)
                return
        except Exception as e:  # noqa: BLE001  (named, counted, run again at the next start)
            lane.note('long-not_measured.txt', f'{test}\tfailed\t{type(e).__name__}: {e}')
            with lock:
                state['failed'] += 1
            return

        def one_mutant(pair):
            i, (mut, unit) = pair
            key = (mut.cls, mut.line, mut.desc)
            have = results.get(key)
            if have is not None:
                if is_kill(have.kind):
                    with lock:
                        killed_units.add(unit)
                return
            # a mutant of a unit that was killed meanwhile is not started
            with lock:
                if unit in killed_units:
                    state['skipped_unit_killed'] += 1
                    return
            text, map2 = vm.apply_mutant(case.lines, case.map_text, mut)
            p = work / f'm{i}.vpr'
            p.write_text(text)
            run = lane.cached_run(p, env, LIMIT)
            p.unlink()
            if killed_for_memory(run):
                with lock:
                    again.setdefault(test, (mode, []))[1].append((mut.cls, mut.line, mut.desc, unit))
                return
            rows = vm.parse_map(map2) if isinstance(mut, vm.MoveMutant) else case.rows
            kind, detail = vm.judge(case.expected, run, rows)
            r = vm.Result(case.test, case.mode, mut.cls, mut.line, mut.desc, kind, run.cpu, run.wall, detail, case.lines[mut.line - 1].strip())
            with lock:
                results[key] = r
                save(out, results)
                state['run'] += 1
                if kind == 'invalid':
                    state['not_measured'] += 1
                elif is_kill(kind):
                    state['kill'] += 1
                    killed_units.add(unit)
                else:
                    state['survivor'] += 1
            if kind == 'invalid':
                lane.note('long-not_measured.txt', f'{test}\t{mut.cls}\t{mut.line}\t{detail[:200]}')

        with concurrent.futures.ThreadPoolExecutor(max_workers=CAP) as pool:
            list(pool.map(one_mutant, enumerate(muts)))

    (HERE / 'long-not_measured.txt').write_text('')
    stop = threading.Event()
    gate.refresh()
    threading.Thread(target=monitor, args=(stop,), daemon=True).start()
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
        list(pool.map(one_test, targets.items()))
    if again:
        with lock:
            retry, state['pass'] = dict(again), 2
            again.clear()
        gate.cap = 4
        for item in retry.items():
            one_test(item)
        for test, (_, wanted) in again.items():
            lane.note('long-not_measured.txt', f'{test}\tmemory\t{len(wanted)} mutants killed for memory twice (or the base)')
            state['not_measured'] += len(wanted)
    stop.set()
    state['pass'] = 'DONE'
    progress()
    return 0


if __name__ == '__main__':
    sys.exit(main())
