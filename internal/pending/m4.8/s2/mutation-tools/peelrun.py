#!/usr/bin/env python3
"""The aimed peel (record 0067 item 20; question 2212's `shadowed` and `backstop`): the double mutant, one unit at a time, in the mutation run's
folder and container, from run.py's parts (its cache, its tool, its stop handlers).

    peelrun.py [--dry-run] [--targets peel-targets.tsv] [--out peel]

For each candidate (test, mode, row R, R's mutant) of a unit, in rank order: run the test's Viper with the rows D dropped (first D is empty), and,
if R reports there, the same with R's own mutant.  A row that reports only once R's mutant is in stands behind R: it joins D (recorded `behind`).  R's mutant LOSES a report the run with D has:
    shadowed    the report is an expected one, and the count falls under the expected count
    backstop    the report is at an expected C line with another category
An `internal` or unmapped report is no kill.  D holds only failing `assert` rows, and `invariant`/`ensures` rows without `acc(` that report at
R's C line: never a resource row or an `exhale`.  An explanation is then made smallest: every row of D it does not need is put back.  Else D grows by the other rows that report at R's C line (if none: by every other `assert` that reports)
and the two runs repeat, at most DEPTH times.  A unit stops at its first explanation; a run without a verdict makes a unit `not-measured`, never
open.

Jobs: the file `peel-jobs` beside this script (read every few seconds) overrides; else 4 from 05:00 to 21:00 UTC unless the day stands in
`open-days`, and else 64 less the other load of the machine (at least 4).  Memory guard as longrun.py.
Resumable: <out>/<uid>.json is written whole per finished unit; a unit is run again only if it was not explained and has a candidate not yet tried
(the cache repeats no finished run).  Progress: peel-progress.txt."""
import collections
import concurrent.futures
import datetime
import hashlib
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
LIMIT = 300
CAP = 64
DEPTH = 16


class Gate(lane.Gate):
    def refresh(self):
        try:
            n = int((HERE / 'peel-jobs').read_text().strip())
        except (OSError, ValueError):
            now = datetime.datetime.now(datetime.timezone.utc)
            days = HERE / 'open-days'
            is_open = days.exists() and f'{now:%Y-%m-%d}' in days.read_text().split()
            if 5 <= now.hour < 21 and not is_open:
                n = 4
            else:
                others = max(0.0, float(Path('/proc/loadavg').read_text().split()[0]) - self.active)
                n = max(4, min(CAP, int(CAP - others)))
        mem = {line.split(':')[0]: int(line.split()[1]) for line in Path('/proc/meminfo').read_text().splitlines()}
        if mem['MemAvailable'] < 40 * 1024 * 1024:
            n = min(n, 4)
        try:
            mx = int(Path('/sys/fs/cgroup/memory.max').read_text())
            cur = int(Path('/sys/fs/cgroup/memory.current').read_text())
        except (OSError, ValueError):
            mx, cur = 0, 0
        with self.cv:
            self.limit = max(0, n)
            if mx and cur > 0.75 * mx:
                self.limit = min(self.limit, max(1, self.active))
            self.cv.notify_all()


GATE = Gate()
lane.GATE = GATE
LOCAL = threading.local()
_ORIGINAL = lane.ORIGINAL


def counted(path, env, timeout, jvm_opts):
    LOCAL.fresh = True
    return _ORIGINAL(path, env, timeout, jvm_opts)


lane.ORIGINAL = counted
FLIGHT: dict[str, threading.Lock] = collections.defaultdict(threading.Lock)
FLIGHT_GUARD = threading.Lock()
# the parsed tests in memory, the least recently used dropped first
CASES: collections.OrderedDict = collections.OrderedDict()
KEPT = 400
CASES_GUARD = threading.Lock()


class NotMeasured(Exception):
    pass


class Test:
    def __init__(self, test: str, mode: str):
        case = lane.load(test)
        if case.mode != mode:
            raise RuntimeError(f'the kept Viper is of mode {case.mode}, the targets of {mode}')
        targets, measures = vm.row_targets(case, lane.CLASSES, 'expected')
        self.case = case
        self.muts = {(m.cls, m.line, m.desc): m for m in vm.generate(case.lines, targets, lane.CLASSES, measures=measures, positive=not case.expected)}
        self.by_line = collections.defaultdict(list)
        for r in case.rows:
            self.by_line[r.vpr_line].append(r)
        self.expected = case.expected
        self.expected_lines = {(f, n) for _c, f, n in case.expected}

    def reports_of(self, line: int) -> list:
        """(category, file, C line) of the map's user rows of a Viper line."""
        return sorted({(r.category, r.file or self.case.test, r.line) for r in self.by_line.get(line, []) if r.category != 'internal'})


def test_of(test: str, mode: str) -> Test:
    with CASES_GUARD:
        have = CASES.get((test, mode))
        if have is not None:
            CASES.move_to_end((test, mode))
    if have is None:
        have = Test(test, mode)
        with CASES_GUARD:
            have = CASES.setdefault((test, mode), have)
            while len(CASES) > KEPT:
                CASES.popitem(last=False)
    return have


def run_of(t: Test, env, work: Path, dropped: frozenset, mut, stats: dict):
    """The run of the test's Viper with the lines `dropped` (and, with `mut`, R's mutant too)."""
    drops = set(dropped) | (set(mut.drops) if mut else set())
    edits = dict(mut.edits) if mut else {}
    text, _map = vm.lm.apply(t.case.lines, t.case.map_text, vm.lm.Mutant('peel', 0, '', edits=edits, drops=drops))
    key = hashlib.sha256(text.encode()).hexdigest()
    p = work / f'{key[:16]}.vpr'
    with FLIGHT_GUARD:
        flight = FLIGHT[key]
    with flight:
        p.write_text(text)
        LOCAL.fresh = False
        run = lane.cached_run(p, env, LIMIT)
        p.unlink()
    if LOCAL.fresh:
        stats['silicon'] += 1
        stats['cpu'] += run.cpu
        stats['wall'] += run.wall
    else:
        stats['cached'] += 1
    if run.problem and not run.errors:
        raise NotMeasured(run.problem)
    return run


def mapped_of(t: Test, run):
    if run.verified:
        return collections.Counter(), []
    mapped, problems = vm.map_errors(run.errors, t.case.rows)
    if problems and not mapped and all(p.startswith('unmapped unknown') for p in problems):
        raise NotMeasured('; '.join(problems)[:200])
    return mapped, problems


def lost_by(t: Test, keyword: str, mine: list, mapped, mapped2) -> tuple[str, list, list]:
    """('shadowed' | 'backstop' | '', the report lost, every user report lost) of R's mutant against the run with the same rows dropped."""
    lost = [k for k in mapped if mapped2[k] < mapped[k] and k[0] != 'internal']
    if keyword == 'assert':
        lost = [k for k in lost if k in mine]
    shadowed = [k for k in lost if k in t.expected and mapped2[k] < t.expected[k]]
    backstop = [k for k in lost if k not in t.expected and (k[1], k[2]) in t.expected_lines]
    if shadowed:
        return 'shadowed', shadowed[0], lost
    if backstop:
        return 'backstop', backstop[0], lost
    return '', None, lost


def smallest(t: Test, env, work: Path, line: int, mut, stats: dict, dropped: frozenset, how: str, lost) -> tuple[frozenset, str, list]:
    """`dropped` without every row that the explanation does not need (one row at a time, until none goes); a run without a verdict keeps its row."""
    keyword = t.case.lines[line - 1].split()[0]
    mine = t.reports_of(line)
    again = True
    while again:
        again = False
        for n in sorted(dropped):
            fewer = dropped - {n}
            if not fewer or n not in dropped:
                continue
            try:
                run = run_of(t, env, work, fewer, None, stats)
                mapped, _ = mapped_of(t, run)
                if run.verified or (keyword != 'requires' and line not in {e.line for e in run.errors}):
                    continue
                mapped2, _ = mapped_of(t, run_of(t, env, work, fewer, mut, stats))
            except NotMeasured:
                continue
            h, k, _all = lost_by(t, keyword, mine, mapped, mapped2)
            if h and (h == how or h == 'shadowed'):
                dropped, how, lost, again = fewer, h, k, True
    return dropped, how, lost


def front_of(t: Test, env, work: Path, stats: dict, dropped: frozenset) -> list:
    """The dropped rows of an explanation; `behind`: the row does not report while R stands, only once R's mutant is in."""
    out = []
    for n in sorted(dropped):
        try:
            reports = n in {e.line for e in run_of(t, env, work, dropped - {n}, None, stats).errors}
        except NotMeasured:
            reports = None
        out.append({'line': n, 'row': t.case.lines[n - 1].strip(), 'report': t.reports_of(n), 'behind': None if reports is None else not reports})
    return out


def peel(t: Test, env, work: Path, line: int, mut, stats: dict) -> dict:
    """One candidate: how it ended."""
    lines = t.case.lines
    keyword = lines[line - 1].split()[0]
    mine = t.reports_of(line)
    at = {(f, n) for _c, f, n in mine}
    dropped: frozenset = frozenset()
    reported, other, mapped, problems = False, [], None, []
    for depth in range(DEPTH + 1):
        run = run_of(t, env, work, dropped, None, stats)
        mapped, problems = mapped_of(t, run)
        if depth == 0 and (run.verified or mapped != vm.Counts(t.expected)):
            return {'end': 'base-differs', 'depth': 0}
        if run.verified:
            return {'end': 'verified', 'depth': depth, 'row_reported': reported, 'dropped': sorted(dropped)}
        error_lines = {e.line for e in run.errors}

        def droppable(n: int) -> bool:
            # a failing `assert` carries no resource and assumes only what failed.  An `invariant` or `ensures` that reports may go too, but only
            # one without `acc(`: without a resource row the program is another one, and any check of the place would report.  Never an `exhale`
            if n == line or n in dropped or not 0 < n <= len(lines):
                return False
            m = vm.CHECK_LINE_RE.match(lines[n - 1])
            return bool(m) and (m.group(2) == 'assert' or (m.group(2) in ('invariant', 'ensures') and 'acc(' not in m.group(3)))

        def near_of(numbers) -> set:
            return {n for n in numbers if droppable(n) and any((f, ln) in at for _c, f, ln in t.reports_of(n))}

        behind: set = set()
        if line in error_lines or (keyword == 'requires' and depth):
            reported = reported or line in error_lines
            run2 = run_of(t, env, work, dropped, mut, stats)
            mapped2, _problems2 = mapped_of(t, run2)
            how, what, lost = lost_by(t, keyword, mine, mapped, mapped2)
            # (at depth 0 the mutant is a survivor of the run: nothing is claimed from it)
            if depth and how:
                least, how, what = smallest(t, env, work, line, mut, stats, dropped, how, what)
                return {'end': how, 'depth': depth, 'lost': what, 'row_report': mine, 'dropped': sorted(least), 'dropped_at_first': sorted(dropped),
                        'front': front_of(t, env, work, stats, least)}
            other = sorted({tuple(k) for k in lost}) or other
            # rows that report only once R's mutant is in: they stand behind R and take its report over
            behind = near_of({e.line for e in run2.errors})

        add = near_of(error_lines) | behind
        if not add:
            add = {n for n in error_lines if droppable(n) and lines[n - 1].lstrip().startswith('assert ')}
        if not add:
            end = 'nothing-to-drop'
            break
        dropped |= add
    else:
        end = 'depth'
    internal = sum(n for k, n in mapped.items() if k[0] == 'internal') + len(problems)
    return {'end': end, 'depth': len(dropped) and depth, 'row_reported': reported or line in error_lines, 'dropped': sorted(dropped),
            'silicon_own_reports': internal, 'lost_elsewhere': other}


def read_targets(path: Path):
    out: dict[str, list] = collections.defaultdict(list)
    for row in path.read_text().split('\n'):
        if row:
            uid, rank, tier, test, mode, line, cls, desc = row.split('\t')
            out[uid].append({'rank': int(rank), 'tier': int(tier), 'test': test, 'mode': mode, 'line': int(line), 'cls': cls, 'desc': desc})
    for c in out.values():
        c.sort(key=lambda x: x['rank'])
    return out


def one_unit(uid: str, cands: list, env, out: Path) -> str:
    at = out / f'{uid}.json'
    ids = [[c['test'], c['mode'], c['line'], c['cls'], c['desc']] for c in cands]
    try:
        old = json.loads(at.read_text())
        if old['state'] in ('shadowed', 'backstop') or (old['state'] == 'open' and all(i in old['ids'] for i in ids)):
            return old['state']
    except (OSError, ValueError, KeyError):
        pass
    work = HERE / 'tmp' / 'peel' / uid
    work.mkdir(parents=True, exist_ok=True)
    stats = {'silicon': 0, 'cached': 0, 'cpu': 0.0, 'wall': 0.0}
    start = time.time()
    tried, state, found, unmeasured = [], 'open', None, []
    for c, ident in zip(cands, ids):
        try:
            t = test_of(c['test'], c['mode'])
            mut = t.muts.get((c['cls'], c['line'], c['desc']))
            if mut is None:
                raise NotMeasured('the target is no mutant of this tool')
            res = peel(t, env, work, c['line'], mut, stats)
        except Exception as e:  # noqa: BLE001  (named; the unit is not measured, never open)
            unmeasured.append(f"{c['test']} V{c['line']}: {type(e).__name__}: {e}"[:300])
            tried.append({**c, 'end': 'not-measured'})
            continue
        tried.append({**c, **res, 'row': t.case.lines[c['line'] - 1].strip()})
        if res['end'] in ('shadowed', 'backstop'):
            state, found = res['end'], tried[-1]
            break
    if found is None and (unmeasured or any(x['end'] == 'base-differs' for x in tried)):
        state = 'not-measured'
    rec = {'uid': uid, 'state': state, 'found': found, 'tried': tried, 'ids': ids, 'not_measured': unmeasured, 'stats': stats,
           'seconds': time.time() - start}
    tmp = at.with_suffix('.tmp')
    tmp.write_text(json.dumps(rec) + '\n')
    tmp.rename(at)
    return state


def main() -> int:
    args = sys.argv[1:]

    def value(name, default):
        return args[args.index(name) + 1] if name in args else default

    targets = read_targets(Path(value('--targets', HERE / 'peel-targets.tsv')))
    out = HERE / value('--out', 'peel')
    total = len(targets)
    if '--dry-run' in args:
        by_test = collections.defaultdict(list)
        for cands in targets.values():
            for c in cands:
                by_test[(c['test'], c['mode'])].append((c['cls'], c['line'], c['desc']))
        missing = sum(w not in test_of(*k).muts for k, wanted in by_test.items() for w in wanted)
        print(f'{total} units, {sum(map(len, targets.values()))} candidates, {len(by_test)} tests; {missing} are no mutant of this tool; nothing run')
        return 1 if missing else 0
    rt.install_stop_handlers()
    env = vm.silicon_env()
    out.mkdir(parents=True, exist_ok=True)
    states: collections.Counter = collections.Counter()
    lock = threading.Lock()
    start = time.time()

    def progress(word=''):
        with lock:
            text = (f"{time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())}  limit {GATE.limit}  active {GATE.active}  units {sum(states.values())}/{total}  "
                    f"{dict(states)}  silicon_runs {lane.RUNS['silicon']}  cached {lane.RUNS['cached']}  hours {(time.time() - start) / 3600:.2f} {word}\n")
        (HERE / 'peel-progress.txt').write_text(text)

    def monitor(stop):
        last = 0.0
        while not stop.is_set():
            GATE.refresh()
            if time.time() - last >= 15:
                progress()
                last = time.time()
            stop.wait(5)

    def one(item):
        try:
            state = one_unit(item[0], item[1], env, out)
        except Exception as e:  # noqa: BLE001
            lane.note('peel-failed.txt', f'{item[0]}: {type(e).__name__}: {e}')
            state = 'failed'
        with lock:
            states[state] += 1

    stop = threading.Event()
    GATE.refresh()
    threading.Thread(target=monitor, args=(stop,), daemon=True).start()
    with concurrent.futures.ThreadPoolExecutor(max_workers=CAP) as pool:
        list(pool.map(one, targets.items()))
    stop.set()
    progress('DONE')
    return 0


if __name__ == '__main__':
    sys.exit(main())
