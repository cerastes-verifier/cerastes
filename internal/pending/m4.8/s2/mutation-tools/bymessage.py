#!/usr/bin/env python3
"""The mutation run's results read by record 0067 item 20's unit: (origin, mutant class, error category, message).  No Silicon.

usage (from the worktree):
    python3 S/lane-m/bymessage.py --results all.jsonl --vpr DIR --tests BASE_TREE --out DIR [--origins origins.tsv]
    python3 S/lane-m/bymessage.py --self-check

- message: the position map's diagnostic of the mutated line, quoted names and digits folded; category: the map's (the user rows of the
  line, else its `internal` ones).  A line without a map row (an `exhale`) has no message; without an origin its folded row stands for it,
  so that two exhales of different shapes are never one unit (fail closed).
- origin: column `origin` of origins.tsv for (test, mode, Viper line); for an `exhale` also its `jump`.  Without --origins the column is empty
  and the table is coarser than the rule (a unit without a kill here has none with origins either; the reverse does not hold).
  With --by-caller the rows of the SHARED_HELPERS are keyed by origin and first caller.  --unreached adds each origin without any mutant as an
  open unit of its own (open.txt; a `decreases` of a loop or a function has no class that drops it).
- kill: for a class that drops or weakens a row, only `lost` or `verified` (not `new`, item 20); for the classes that move, double or negate a
  statement, the tool's verdict.  `amount-raised`, `guard-true`, `bound-strengthened` and `bound-moved` make no kill of their own: their unit
  is explained by a kill of a dropped or weakened mutant of the same (origin, category, message).
- forms (published, not blocking): (place kinds, guarded, quantified, top operator, and for a bound class the changed comparison) per unit.

Writes units.tsv (every unit), open.txt (each open unit with one example, and whether a must-fail test of the corpus expects that very
message), forms.tsv (the forms without a kill inside a unit that has one) and summary.txt."""
from __future__ import annotations

import argparse
import collections
import csv
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE.parents[3]
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm  # noqa: E402

# classes whose kill must lose an expected error (item 20: "for a dropped row only ... lost or verified"); a weakened row is held to the same
STRICT = vm.DROPS_OR_WEAKENS | frozenset(c for c in vm.CLASSES if c.endswith('-dropped') or c == 'chain-cond-side')
QUOTED = re.compile(r'`[^`]*`')
DIGITS = re.compile(r'\d+')
# the text of a string literal in a message (`the string literal "ab\x0cd"`): the units of one row differ by the literal alone
LITERAL = re.compile(r'"(?:\\.|[^"\\])*"')


def fold(message: str) -> str:
    return DIGITS.sub('0', QUOTED.sub('`_`', LITERAL.sub('"_"', message)))


def is_kill(cls: str, kind: str) -> bool:
    if cls in vm.STRENGTHENING:
        return False
    return kind in ('lost', 'verified') if cls in STRICT else kind in ('lost', 'verified', 'new')


def keyword_of(row: str) -> str:
    return row.split(' ', 1)[0] if row else '?'


def form_of(cls: str, row: str, desc: str) -> tuple[str, ...]:
    """A rough shape of a row: what kind of place it names, whether it is guarded or quantified, its top operator."""
    t = re.sub(r'^\s*(assert|requires|ensures|invariant|exhale|decreases)\s*', '', row)
    kinds = set()
    for name, rx in (('value', r'\.v_'), ('init', r'\.d_'), ('live', r'\.lv\b|lvloc'), ('token', r'\.tok\b'), ('ghost', r'\b(kv|kd|kt|kl|ta|av|ad)_'),
                     ('loc', r'\bloc\('), ('member', r'\bmember\('), ('pred', r'\bP_|\bPW_')):
        if re.search(rx, t):
            kinds.add(name)
    quantified = 'forperm' if t.startswith('forperm') else ('forall' if re.search(r'\bforall\b', t) else '-')
    arrows = vm.top_level(t, '==>')
    tail = vm.unwrap(t[arrows[-1] + 3:].strip()) if arrows else t
    top = 'atom'
    for op in ('||', '&&', '==', '!=', '>=', '<=', '>', '<'):
        if vm.top_level(tail, op):
            top = op
            break
    if tail.startswith('!'):
        top = '!'
    compared = ''
    if cls in vm.BOUND_CLASSES:
        m = vm.COMPARED_RE.search(desc)
        compared = vm.shape(m.group(1)) if m else '?'
    return (','.join(sorted(kinds)) or '-', 'guarded' if arrows else '-', quantified, top, compared)


class Maps:
    def __init__(self, vpr: Path):
        self.vpr, self.cache = vpr, {}

    def rows(self, test: str, mode: str) -> dict[int, list]:
        key = (test, mode)
        if key not in self.cache:
            by: dict[int, list] = collections.defaultdict(list)
            for r in vm.parse_map((self.vpr / f'{test}.{mode}.vpr.map').read_text()):
                by[r.vpr_line].append(r)
            self.cache[key] = by
        return self.cache[key]

    def entry(self, test: str, mode: str, line: int) -> tuple[str, str]:
        """(category, folded message) of a Viper line: of its user rows, else of its internal ones; ('', '') without a row."""
        rows = self.rows(test, mode).get(line, [])
        rows = [r for r in rows if r.category != 'internal'] or rows
        return ('+'.join(sorted({r.category for r in rows})), ' || '.join(sorted({fold(r.message) for r in rows})))


# helpers that compute their own condition and are shared by several callers: the second count keys them by origin and caller
SHARED_HELPERS = frozenset({'ending_row', 'exit_share_row', 'cell_held_row', 'wand_row', 'push_clauses'})


def read_origins(path: Path | None, wanted: set | None = None, callers: bool = False):
    """(test, mode, Viper line) -> (origin, jump).  `callers`: the origin of a row built by a shared helper is `origin<first caller`.
    `wanted`: keep only these (test, mode) pairs (the table has millions of rows)."""
    by_row: dict[tuple[str, str, int], tuple[str, str]] = {}
    if path is None:
        return by_row
    with path.open(newline='') as f:
        head = f.readline().rstrip('\n').split('\t')
        at = {name: i for i, name in enumerate(head)}
        for line in f:
            x = line.rstrip('\n').split('\t')
            x += [''] * (len(head) - len(x))
            if wanted is not None and (x[at['test']], x[at['mode']]) not in wanted:
                continue
            origin = x[at['origin']]
            if callers and x[at['function']] in SHARED_HELPERS:
                origin += '<' + x[at['callers']].split(',')[0]
            by_row[(x[at['test']], x[at['mode']], int(x[at['vpr_line']]))] = (origin, x[at['jump']])
    return by_row


def expected_messages(tree: Path, vpr: Path, maps: Maps) -> dict[tuple[str, str], list[str]]:
    """(category, folded message) -> the must-fail tests that expect an error of that row's category at its C line."""
    out: dict[tuple[str, str], set[str]] = collections.defaultdict(set)
    vm.rt.ROOT = tree
    for f in sorted(vpr.rglob('*.vpr')):
        rel, _, mode = str(f.relative_to(vpr))[:-4].rpartition('.')
        src = tree / rel
        if not src.is_file():
            continue
        exp = vm.rt.read_header(src)
        if isinstance(exp, vm.rt.HeaderError) or exp.kind != 'error':
            continue
        want = {(c, fi, n) for c, fi, n in vm.expected_mapped(exp, rel)}
        for rows in maps.rows(rel, mode).values():
            for r in rows:
                if (r.category, r.file, r.line) in want:
                    out[(r.category, fold(r.message))].add(rel)
    return {k: sorted(v) for k, v in out.items()}


def unit_key(r, maps: Maps, origins) -> tuple[str, str, str, str]:
    """(origin, class, category, message) of one mutant's result (or of one mutant not yet run)."""
    cls = vm.effective_class(r, r.row)
    category, message = maps.entry(r.test, r.mode, r.line)
    origin, jump = origins.get((r.test, r.mode, r.line), ('', ''))
    if keyword_of(r.row) == 'exhale' and jump:
        origin = f'{origin} {jump}'
    if not message:
        category = category or keyword_of(r.row)
        if not origin:
            message = 'row: ' + vm.shape(r.row)
    return (origin, cls, category, message)


def read_units(results, maps: Maps, origins) -> tuple[dict, dict, int]:
    """units[(origin, class, category, message)] and, per unit, forms[form] = [survived, killed]; also how many results had no origin."""
    units: dict[tuple, dict] = {}
    forms: dict[tuple, dict] = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0]))
    no_origin = 0
    for r in results:
        if r.cls == 'base':
            continue
        key = unit_key(r, maps, origins)
        cls = key[1]
        if origins and (r.test, r.mode, r.line) not in origins:
            no_origin += 1
        u = units.setdefault(key, {'killed': 0, 'survived': 0, 'new_only': 0, 'invalid': 0, 'tests': set(), 'example': None})
        if r.kind == 'invalid':
            u['invalid'] += 1
            continue
        u['tests'].add(r.test)
        killed = is_kill(cls, r.kind)
        forms[key][form_of(cls, r.row, r.desc)][int(killed)] += 1
        if killed:
            u['killed'] += 1
        else:
            u['survived'] += 1
            u['new_only'] += r.kind == 'new'
            if u['example'] is None:
                u['example'] = r
    return units, forms, no_origin


def states(units: dict) -> dict:
    """unit -> killed | open | explained (a strengthening unit, by a dropped or weakened kill of the same check) | not-measured"""
    explaining = {(k[0], k[2], k[3]) for k, u in units.items() if k[1] in vm.DROPS_OR_WEAKENS and u['killed']}
    out = {}
    for k, u in units.items():
        if u['killed']:
            out[k] = 'killed'
        elif not u['survived'] and not u['invalid']:
            out[k] = 'killed'
        elif k[1] in vm.STRENGTHENING and (k[0], k[2], k[3]) in explaining:
            out[k] = 'explained'
        elif not u['survived']:
            out[k] = 'not-measured'
        else:
            out[k] = 'open'
    return out


def read_unreached(path: Path | None) -> list[dict]:
    """edg-backend's origins with a user row or an exhale and no mutant at all (record 0067 item 20: they need a test or a reason too)."""
    if path is None:
        return []
    # no header: origin, jump, function, how, rows, source text
    names = ('origin', 'jump', 'function', 'how', 'rows', 'text')
    return [dict(zip(names, line.split('\t'))) for line in path.read_text().split('\n') if line]


def write(out: Path, units, forms, no_origin, expected, origins, results, unreached=()) -> str:
    out.mkdir(parents=True, exist_ok=True)
    state = states(units)
    order = sorted(units, key=lambda k: (state[k] != 'open', -units[k]['survived'], k))
    with (out / 'units.tsv').open('w') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['state', 'origin', 'class', 'category', 'message', 'killed', 'survived', 'survived_new_only', 'invalid', 'tests'])
        for k in order:
            u = units[k]
            w.writerow([state[k], *k, u['killed'], u['survived'], u['new_only'], u['invalid'], len(u['tests'])])
    covering = [k for k in units if k[1] not in vm.STRENGTHENING]
    opened = [k for k in order if state[k] == 'open']
    with (out / 'open.txt').open('w') as f:
        for k in opened:
            u, r = units[k], units[k]['example']
            aimed = expected.get((k[2], k[3]), [])
            f.write(f'{k[1]} | {k[2]} | {k[0] or "-"} | {k[3]}\n')
            f.write(f'    survived {u["survived"]} ({u["new_only"]} with a new error only), tests {len(u["tests"])}; example {r.test} ({r.mode}) V{r.line} {r.kind}: {r.row[:200]}\n')
            f.write(f'    must-fail tests that expect this message: {len(aimed)}' + (f' (e.g. {aimed[0]})' if aimed else '') + '\n')
        for x in unreached:
            f.write(f'(no mutant) | {x.get("origin", "")} {x.get("jump", "")} | {x.get("function", "")} | {x.get("how", "")} | rows {x.get("rows", "")}\n')
    uncovered = []
    with (out / 'forms.tsv').open('w') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['origin', 'class', 'category', 'message', 'places', 'guarded', 'quantified', 'top', 'compared', 'survived'])
        for k in order:
            if state[k] != 'killed':
                continue
            for form, (survived, killed) in sorted(forms[k].items()):
                if survived and not killed:
                    uncovered.append(k)
                    w.writerow([*k, *form, survived])
    lines = [f'results {sum(r.cls != "base" for r in results)}' + (f', of them without an origin {no_origin}' if origins else '; NO ORIGINS (the column is empty)'),
             f'units {len(units)}: covering classes {len(covering)}, of them open {sum(state[k] == "open" for k in covering)}, not measured '
             f'{sum(state[k] == "not-measured" for k in covering)}',
             f'strengthening classes {len(units) - len(covering)}: open (unexplained) {sum(state[k] == "open" and k[1] in vm.STRENGTHENING for k in units)}, '
             f'explained by a dropped or weakened kill {sum(state[k] == "explained" for k in units)}',
             f'open units whose every survivor reports a new error only: {sum(units[k]["new_only"] == units[k]["survived"] for k in opened)}',
             f'open units whose message a must-fail test expects: {sum(bool(expected.get((k[2], k[3]))) for k in opened)}; none expects it: '
             f'{sum(not expected.get((k[2], k[3])) for k in opened)}',
             f'open by class: {dict(collections.Counter(k[1] for k in opened).most_common())}',
             f'open by category: {dict(collections.Counter(k[2] for k in opened).most_common())}',
             f'units with a kill that have a form without one: {len(set(uncovered))} of {sum(state[k] == "killed" for k in units)}']
    if unreached:
        lines.append(f'origins without any mutant (open units of their own): {len(unreached)}; open in all, covering and strengthening and these: '
                     f'{len(opened) + len(unreached)}')
    text = '\n'.join(lines) + '\n'
    (out / 'summary.txt').write_text(text)
    return text


def self_check() -> int:
    """Synthetic results: the strict kill, the folding, the origin column, the exhale and the strengthening rules."""
    import tempfile
    with tempfile.TemporaryDirectory(dir=HERE) as tmp:
        vpr = Path(tmp) / 'vpr'
        (vpr / 't').mkdir(parents=True)
        rows = ['1\tassert.failed\tpermission\tt/a.c\t3\t1\treads `*p` without owning it',
                '2\tassert.failed\tpermission\tt/a.c\t4\t1\treads `*q` without owning it',
                '3\tassert.failed\toverflow\tt/a.c\t5\t1\tadding 12 overflows']
        (vpr / 't/a.c.c23.vpr.map').write_text('\n'.join(rows) + '\n')

        def res(cls, line, kind, row='assert x > none', desc='line: `0 <= k` widened'):
            return vm.Result('t/a.c', 'c23', cls, line, desc, kind, 0.0, 0.0, '', row)

        maps = Maps(vpr)
        # two names of one message are one unit; `new` alone does not kill a dropped row
        units, _, _ = read_units([res('assert-dropped', 1, 'same'), res('assert-dropped', 2, 'new')], maps, {})
        assert len(units) == 1 and list(states(units).values()) == ['open'], units
        units, _, _ = read_units([res('assert-dropped', 1, 'same'), res('assert-dropped', 2, 'lost')], maps, {})
        assert list(states(units).values()) == ['killed'], units
        for cls in ('clause-dropped', 'conjunct-dropped', 'bound-widened', 'exhale-dropped'):
            assert not is_kill(cls, 'new') and is_kill(cls, 'lost') and is_kill(cls, 'verified'), cls
        assert is_kill('freeze-moved', 'new') and not is_kill('amount-raised', 'lost')
        # another class of one check is another unit
        units, _, _ = read_units([res('assert-dropped', 1, 'lost'), res('conjunct-dropped', 1, 'same')], maps, {})
        assert sorted(states(units).values()) == ['killed', 'open'], units
        # the origin splits one text into two units
        origins = {('t/a.c', 'c23', 1): ('lower.cpp:10', ''), ('t/a.c', 'c23', 2): ('lower.cpp:20', '')}
        units, _, n = read_units([res('assert-dropped', 1, 'same'), res('assert-dropped', 2, 'lost')], maps, origins)
        assert len(units) == 2 and n == 0 and sorted(states(units).values()) == ['killed', 'open'], units
        # an exhale has no map row: without an origin its folded row keeps two shapes apart; with one, the jump does
        ex = [res('exhale-dropped', 7, 'lost', 'exhale acc(v_x__0.v_int)'), res('exhale-dropped', 8, 'same', 'exhale acc(loc(block_of(t__1), 0).tok)')]
        units, _, _ = read_units(ex, maps, {})
        assert len(units) == 2, units
        origins = {('t/a.c', 'c23', 7): ('lower.cpp:30', 'goto l_end'), ('t/a.c', 'c23', 8): ('lower.cpp:30', 'goto l_brk')}
        units, _, _ = read_units(ex, maps, origins)
        assert sorted(k[0] for k in units) == ['lower.cpp:30 goto l_brk', 'lower.cpp:30 goto l_end'], units
        # a strengthening unit is explained only by a dropped or weakened kill of the same check
        units, _, _ = read_units([res('amount-raised', 1, 'same')], maps, {})
        assert list(states(units).values()) == ['open']
        units, _, _ = read_units([res('amount-raised', 1, 'same'), res('assert-dropped', 1, 'lost')], maps, {})
        assert sorted(states(units).values()) == ['explained', 'killed'], units
        units, _, _ = read_units([res('amount-raised', 1, 'same'), res('assert-dropped', 3, 'lost')], maps, {})
        assert sorted(states(units).values()) == ['killed', 'open'], units
        # a run without a verdict is no kill
        units, _, _ = read_units([res('assert-dropped', 3, 'invalid')], maps, {})
        assert list(states(units).values()) == ['not-measured']
        assert fold('adding 12 to `a`') == 'adding 0 to `_`'
        assert fold('literal "ab\\x0cd" it holds') == fold('literal "xy\\"z..." it holds') == 'literal "_" it holds'
        assert fold('calls `_`, "a" and "b"') == 'calls `_`, "_" and "_"'
        # the origins file is read by its column names
        o = Path(tmp) / 'o.tsv'
        o.write_text('test\tmode\tvpr_line\trow\torigin\tfunction\thow\tjump\tcallers\tcategory\tflag\n'
                     't/a.c\tc23\t7\texhale\tlower.cpp:30\tf\texhale\tgoto l_end\t\t\t\n')
        assert read_origins(o) == {('t/a.c', 'c23', 7): ('lower.cpp:30', 'goto l_end')}
        assert read_origins(o, {('t/b.c', 'c23')}) == {}
        o.write_text('test\tmode\tvpr_line\trow\torigin\tfunction\thow\tjump\tcallers\tcategory\tflag\n'
                     't/a.c\tc23\t1\tassert\tlower.cpp:30\tending_row\temit\t\t50,60\tpermission\t\n'
                     't/a.c\tc23\t2\tassert\tlower.cpp:30\tending_row\temit\t\t70\tpermission\t\n'
                     't/a.c\tc23\t3\tassert\tlower.cpp:31\tother\temit\t\t70\toverflow\t\n')
        plain, called = read_origins(o), read_origins(o, None, True)
        assert plain[('t/a.c', 'c23', 1)] == plain[('t/a.c', 'c23', 2)] == ('lower.cpp:30', '')
        assert called[('t/a.c', 'c23', 1)] == ('lower.cpp:30<50', '') and called[('t/a.c', 'c23', 2)] == ('lower.cpp:30<70', '')
        assert called[('t/a.c', 'c23', 3)] == ('lower.cpp:31', '')
    print('self-check OK')
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--results', type=Path)
    ap.add_argument('--vpr', type=Path)
    ap.add_argument('--tests', type=Path, help='the tree the regeneration was made from')
    ap.add_argument('--origins', type=Path)
    ap.add_argument('--by-caller', action='store_true', help='key the rows of a shared helper by origin and first caller')
    ap.add_argument('--unreached', type=Path, help="edg-backend's origins-unreached.tsv: each is an open unit of its own")
    ap.add_argument('--out', type=Path)
    ap.add_argument('--self-check', action='store_true')
    a = ap.parse_args()
    if a.self_check:
        return self_check()
    if not (a.results and a.vpr and a.tests and a.out):
        ap.error('--results, --vpr, --tests and --out are needed')
    results = vm.load_results(a.results)
    maps = Maps(a.vpr)
    origins = read_origins(a.origins, {(r.test, r.mode) for r in results}, a.by_caller)
    units, forms, no_origin = read_units(results, maps, origins)
    print(write(a.out, units, forms, no_origin, expected_messages(a.tests, a.vpr, maps), origins, results, read_unreached(a.unreached)), end='')
    return 0


if __name__ == '__main__':
    sys.exit(main())
