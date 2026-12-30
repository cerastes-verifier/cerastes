#!/usr/bin/env python3
"""Lane M runner (2212): viper_mutate over every must-fail C/C++ test of a kept regeneration, resumable.

    run.py                (inside the container; everything is relative to the folder of this file)
      tree/   the frozen checkout (scripts, tests, doc) with the new viper_mutate.py
      vpr/    the frozen base's regeneration
      cache/  one JSON per Silicon run (content hash), so a killed run repeats only the runs in flight
      out/    <slug>.jsonl per finished test (the tool's --out format), written whole by rename
      progress.txt          the one file to read
      base_differs.txt      tests whose unmutated Viper does not give the expected errors (no mutant of theirs ran)
      not_measured.txt      runs a limit ended (time-out) and other runs without a clean verdict
      jobs                  optional: the number of Silicon runs at once, read every few seconds (overrides the schedule)

The number of runs at once: 4 from 05:00 to 21:00 UTC; at night NIGHT, less what the machine's other load takes (at least 4).
First every test's unmutated Viper is run (it orders the tests: short first, a base over 120 s last), then the mutants."""
import concurrent.futures
import dataclasses
import datetime
import hashlib
import json
import os
import sys
import threading
import time
from pathlib import Path

LANE = Path(__file__).resolve().parent
sys.path.insert(0, str(LANE / 'tree' / 'scripts'))
import run_tests as rt  # noqa: E402
import viper_mutate as vm  # noqa: E402

NIGHT = 64
# tests in flight: most short ones have a few mutants, so as many as runs
TESTS_AT_ONCE = 64
LOAD_CEILING = 140
CLASSES = frozenset(vm.CLASSES)
TIMEOUT = 300

for d in ('cache', 'out', 'tmp'):
    (LANE / d).mkdir(exist_ok=True)


class Gate:
    """At most limit() Silicon runs at once."""

    def __init__(self):
        self.cv = threading.Condition()
        self.active = 0
        self.limit = 4

    def refresh(self):
        try:
            n = int((LANE / 'jobs').read_text().strip())
        except (OSError, ValueError):
            hour = datetime.datetime.now(datetime.timezone.utc).hour
            # question 2346 (the owner, 2026-12-30): the days named in `open-days` (one YYYY-MM-DD a line, UTC) run on the night's terms
            days = LANE / 'open-days'
            is_open = days.exists() and f'{datetime.datetime.now(datetime.timezone.utc):%Y-%m-%d}' in days.read_text().split()
            if 5 <= hour < 21 and not is_open:
                n = 4
            else:
                load = float(Path('/proc/loadavg').read_text().split()[0])
                others = max(0.0, load - self.active)
                n = max(4, min(NIGHT, int(LOAD_CEILING - others)))
        mem = {line.split(':')[0]: int(line.split()[1]) for line in Path('/proc/meminfo').read_text().splitlines()}
        if mem['MemAvailable'] < 40 * 1024 * 1024:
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
LOCK = threading.Lock()
RUNS = {'silicon': 0, 'cached': 0}
ORIGINAL = vm.run_silicon


def note(name, line):
    with LOCK:
        with (LANE / name).open('a') as f:
            f.write(line + '\n')


def cached_run(path, env, timeout=TIMEOUT, jvm_opts=None):
    opts = vm.JVM_OPTS if jvm_opts is None else jvm_opts
    key = hashlib.sha256(path.read_bytes() + repr((opts, rt.silicon_exhale_args(path), timeout)).encode()).hexdigest()
    at = LANE / 'cache' / key[:2] / f'{key}.json'
    try:
        d = json.loads(at.read_text())
        with LOCK:
            RUNS['cached'] += 1
        return vm.Run(d['verified'], [rt.ReportedError(**e) for e in d['errors']], d['problem'], d['cpu'], d['wall'])
    except (OSError, ValueError):
        pass
    with GATE:
        run = ORIGINAL(path, env, timeout, jvm_opts)
    if rt._STOPPING:
        # the run was ended by our own stop: nothing of it is kept or judged (the handler is about to end the process)
        time.sleep(3600)
    with LOCK:
        RUNS['silicon'] += 1
    # a run without a clean verdict is kept only where the time-out ended it (running it again costs the time-out again); any other is run again.
    # The tool calls every SIGKILL a time-out (memory too): only a run that took the whole time is one.
    if run.problem is None or (run.problem.startswith('timed out') and run.wall >= timeout - 5):
        at.parent.mkdir(exist_ok=True)
        tmp = at.with_suffix(f'.{os.getpid()}.{threading.get_ident()}')
        tmp.write_text(json.dumps({'verified': run.verified, 'errors': [dataclasses.asdict(e) for e in run.errors],
                                   'problem': run.problem, 'cpu': run.cpu, 'wall': run.wall}))
        tmp.rename(at)
    return run


vm.run_silicon = cached_run


def slug(test):
    return test.replace('/', '__')


def load_tests():
    """(test, number of mutants) of every must-fail test with a kept Viper (count.json, written by count.py from the same tool), and the rest."""
    tests, skipped = [], []
    for r in json.loads((LANE / 'count.json').read_text()):
        if r['kind'] != 'error':
            continue
        if r['why'] is not None:
            skipped.append(f"{r['test']}: {r['why']}")
            continue
        strong = sum(n for c, n in r['classes'].items() if c in vm.STRENGTHENING)
        tests.append((r['test'], sum(r['classes'].values()) - strong, strong))
    return tests, skipped


def load(test):
    case = vm.load_case(LANE / 'tree' / test, LANE / 'vpr', CLASSES)
    if isinstance(case, str):
        raise RuntimeError(f'no case: {case}')
    return case


# phase 1: the classes whose kill covers a group; phase 2: the others (a stronger row); both over every test outside tests/long.
# tests/long (every class) runs after them, and only where the file `run-long` stands.
GROUPS = {'1': CLASSES - vm.STRENGTHENING, '2': CLASSES & vm.STRENGTHENING, 'long': CLASSES}
SUFFIX = {'1': '.weak', '2': '.strong', 'long': '.long'}
STATE = {'phase': 'loading', 'tests': 0, 'bases': 0, 'killed': 0, 'survivor': 0, 'invalid': 0, 'base_differs': 0, 'failed': 0}
DONE = {p: {'tests': 0, 'of_tests': 0, 'mutants': 0, 'of_mutants': 0} for p in GROUPS}
START = time.time()


def write_progress():
    with LOCK:
        s, r, done = dict(STATE), dict(RUNS), {p: dict(v) for p, v in DONE.items()}
    rate = r['silicon'] / max(1.0, time.time() - START)
    lines = [f"time {datetime.datetime.now(datetime.timezone.utc):%Y-%m-%dT%H:%M:%SZ}  phase {s['phase']}  limit {GATE.limit}  active {GATE.active}"]
    for p, name in (('1', 'phase 1 (covering classes)'), ('2', 'phase 2 (stronger-row classes)'), ('long', 'tests/long')):
        v = done[p]
        lines.append(f"{name}: tests {v['tests']}/{v['of_tests']}  mutants {v['mutants']}/{v['of_mutants']}")
    lines += [f"killed {s['killed']}  survivor {s['survivor']}  invalid {s['invalid']}  base_differs {s['base_differs']}  failed_items {s['failed']}",
              f"bases {s['bases']}/{s['tests']}  silicon_runs {r['silicon']}  cached {r['cached']}  runs_per_s {rate:.2f}"]
    tmp = LANE / 'progress.tmp'
    tmp.write_text('\n'.join(lines) + '\n')
    tmp.rename(LANE / 'progress.txt')


def monitor(stop):
    last = 0.0
    while not stop.is_set():
        GATE.refresh()
        if time.time() - last >= 30:
            write_progress()
            last = time.time()
        stop.wait(5)


def main():
    rt.install_stop_handlers()
    env = vm.silicon_env()
    stop = threading.Event()
    GATE.refresh()
    threading.Thread(target=monitor, args=(stop,), daemon=True).start()
    tests, skipped = load_tests()
    (LANE / 'skipped.txt').write_text('\n'.join(skipped) + '\n' if skipped else '')
    counts = {t: (weak, strong) for t, weak, strong in tests}
    with LOCK:
        STATE.update(phase='bases', tests=len(tests))
    for name in ('base_differs.txt', 'not_measured.txt', 'failed_tests.txt'):
        (LANE / name).write_text('')
    work = LANE / 'tmp' / 'work'

    def base(item):
        test, n = item[0], item[1] + item[2]
        late, cost = True, 0.0
        try:
            case = load(test)
            d = work / slug(test)
            d.mkdir(parents=True, exist_ok=True)
            p = d / 'base.vpr'
            p.write_text('\n'.join(case.lines))
            run = vm.run_silicon(p, env, jvm_opts=None)
            late, cost = run.wall > 120 or run.problem is not None, run.wall * (n + 1)
        except Exception as e:  # noqa: BLE001
            note('failed_tests.txt', f'{test} (base): {type(e).__name__}: {e}')
        with LOCK:
            STATE['bases'] += 1
        # the long tier after everything else, then a base over 120 s or without a verdict, then short first
        return (test.startswith('tests/long/'), late, cost, test, n)

    done = LANE / 'order.txt'
    kept = [line.split('\t') for line in done.read_text().splitlines()] if done.exists() else []
    if sorted(k[0] for k in kept) == sorted(counts):
        # a resumed run keeps its order: the unmutated runs were all made
        ordered = [(False, False, 0.0, t, int(n)) for t, n, _cost in kept]
        with LOCK:
            STATE['bases'] = len(ordered)
    else:
        with concurrent.futures.ThreadPoolExecutor(max_workers=NIGHT) as pool:
            ordered = sorted(pool.map(base, tests))
        (LANE / 'order.txt').write_text(''.join(f'{t}\t{n}\t{cost:.0f}\n' for _long, _late, cost, t, n in ordered))
    order = [o[3] for o in ordered]
    short = [t for t in order if not t.startswith('tests/long/')]
    long_ = [t for t in order if t.startswith('tests/long/')]
    items = [(p, t, counts[t][int(p) - 1]) for p in ('1', '2') for t in short]
    run_long = (LANE / 'run-long').exists()
    long_items = [('long', t, sum(counts[t])) for t in long_]
    with LOCK:
        STATE['phase'] = 'mutants'
        for p, _t, n in items + long_items:
            DONE[p]['of_tests'] += 1
            DONE[p]['of_mutants'] += n
    if run_long:
        items += long_items

    def one(item):
        p, test, n = item
        classes = GROUPS[p]
        # a file without a suffix is a finished run of every class (made before the classes were split)
        full = LANE / 'out' / f'{slug(test)}.jsonl'
        out = LANE / 'out' / f'{slug(test)}{SUFFIX[p]}.jsonl'
        results, bad = [], None
        try:
            done = full if full.exists() else out if out.exists() else None
            if done is not None:
                results = vm.load_results(done)
                bad = results[0] if results and results[0].kind == 'invalid' and results[0].cls == 'base' else None
                results = [r for r in results if r.cls in classes]
            elif n:
                results, bad = vm.mutate_case(load(test), env, work / f'{slug(test)}{SUFFIX[p]}', classes, 'expected', 0, 1, 16)
                if bad is not None:
                    results = [bad]
                tmp = out.with_name(out.name + '.tmp')
                tmp.write_text(''.join(json.dumps(dataclasses.asdict(r)) + '\n' for r in results))
                tmp.rename(out)
                results = [r for r in results if r.cls != 'base']
        except Exception as e:  # noqa: BLE001  (named, counted, and the test is run again at the next start)
            note('failed_tests.txt', f'{test} ({p}): {type(e).__name__}: {e}')
            with LOCK:
                STATE['failed'] += 1
            return
        for r in results:
            if r.cls != 'base' and r.kind == 'invalid':
                note('not_measured.txt', f'{test}\t{r.cls}\t{r.line}\t{r.detail[:200]}')
        with LOCK:
            DONE[p]['tests'] += 1
            DONE[p]['mutants'] += n
            if bad is not None and (p != '2' or not counts[test][0]):
                STATE['base_differs'] += 1
                differs = True
            else:
                differs = False
            for r in results:
                if r.cls != 'base':
                    STATE[r.verdict] += 1
        if differs:
            note('base_differs.txt', f'{test}: {bad.detail[:300]}')

    with concurrent.futures.ThreadPoolExecutor(max_workers=TESTS_AT_ONCE) as pool:
        list(pool.map(one, items))
    stop.set()
    with LOCK:
        STATE['phase'] = 'DONE' if run_long or not long_ else 'DONE but tests/long (touch run-long and start again to run it)'
    write_progress()
    return 0


if __name__ == '__main__':
    sys.exit(main())
