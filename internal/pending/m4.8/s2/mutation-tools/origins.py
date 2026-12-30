#!/usr/bin/env python3
"""The origin of every check row of the base's regeneration (question 2347 (b)).  Reads S/origin/vpr (<file>.vpr, .map, .origin) and writes
S/origin/origins.tsv (one line per check row and mode) and S/origin/origins-count.txt.  usage: origins.py [jobs]"""
import collections
import concurrent.futures as cf
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import symb  # noqa: E402
import wrap  # noqa: E402

sys.path.insert(0, str(symb.W / 'scripts'))
import viper_mutate as vm  # noqa: E402

vm.rt.ROOT = symb.T
VPR = HERE / 'vpr'
BASE = (symb.W / 'build/m4.8/s1/base-wt/src/vir/lower.cpp').read_text().split('\n')
CHECK = re.compile(r'^\s*(assert|requires|ensures|invariant|exhale|decreases)\b')
NOCLAUSE = re.compile(r'^\s*decreases(\s+_)?\s*$')
sym = symb.Symbols()


def base_line(n):
    """the line of the base's lower.cpp for a line of the patched one (the patch adds lines 4029-4032 in obl and nothing else there)"""
    return n - 4 if n > 4032 else n


def records(path):
    by = collections.defaultdict(lambda: collections.defaultdict(list))
    for line in path.read_text().split('\n'):
        if line:
            n, kind, chain = line.split('\t')
            c = chain.split(',')
            if c not in by[int(n)][kind]:
                by[int(n)][kind].append(c)
    return by


def user_frames(chain):
    """[(line, member function, addr2line name)] of the frames in lower.cpp, innermost first"""
    out = []
    for a in chain:
        fn, p, line = sym.cache[a]
        if p.endswith('src/vir/lower.cpp'):
            out.append((line, symb.enclosing(symb.LOWER, line), fn))
    return out


def passes(frames, name):
    return any(f == name for _, f, _ in frames)


def resolve(frames):
    """index of the first frame that is no wrapper, else None"""
    for i, (line, func, fn) in enumerate(frames):
        if not wrap.is_wrapper(func, line, fn):
            return i
    return None


_memo = {}


def of_chain(chain):
    key = ','.join(chain)
    if key not in _memo:
        frames = user_frames(chain)
        i = resolve(frames)
        _memo[key] = (frames, i)
    return _memo[key]


def jump_of(lines, n):
    """what the `exhale` at 1-based line n stands before"""
    ind = len(lines[n - 1]) - len(lines[n - 1].lstrip())
    for s in lines[n:]:
        t = s.strip()
        i = len(s) - len(s.lstrip())
        if i == ind and (t.startswith('goto ') or t.startswith('label ')):
            word, name = t.split()[:2]
            return f'{word} {re.sub(r"__?[0-9]+", "", name)}'
        if i < ind and t.startswith('}'):
            return 'block-end'
    return 'end'


def origin_of(rec, keyword):
    """(origin line, function, how, chain of further callers, flag)"""
    flag = ''
    chains = []
    if rec.get('obl'):
        chains = [('obl', c) for c in rec['obl']]
    elif keyword == 'decreases' and rec.get('check'):
        # a measure's row is built where its Check is assigned, not where the loop or method is
        chains = [('check', c) for c in rec['check']]
    elif rec.get('stmt'):
        chains = [('stmt', c) for c in rec['stmt']]
    if chains:
        how, c = chains[0]
        frames, i = of_chain(c)
        if how == 'stmt' and i is not None and frames[i][1] == 'emit_full':
            # an item of a full expression whose meta was replaced after obl(): take the line that built the meta
            flag = 'emit_full-no-obl'
        if how == 'stmt' and (i is None or flag):
            if rec.get('meta'):
                how, c = 'meta', rec['meta'][0]
                frames, i = of_chain(c)
    elif rec.get('meta'):
        how, c = 'meta', rec['meta'][0]
        frames, i = of_chain(c)
    else:
        return None
    if i is None:
        return None
    if how == 'stmt':
        if keyword in ('requires', 'ensures', 'invariant'):
            how = 'clause'
        elif keyword == 'exhale':
            how = 'exhale'
        elif passes(frames, 'named_const_check'):
            how = 'named_const'
        elif frames[i][1] == 'block_rows':
            how = 'block_rows'
        elif passes(frames[:i], 'emit_assert') or passes(frames[:i], 'emit_ending_assert') or passes(frames[:i], 'emit_marked_row'):
            how = 'emit'
    outer = [f'{base_line(ln)}' for ln, fc, fn in frames[i + 1:i + 3] if not wrap.is_wrapper(fc, ln, fn)]
    others = sorted({of_chain(x)[0][of_chain(x)[1]][0] for _, x in chains[1:] if of_chain(x)[1] is not None} - {frames[i][0]}) if chains else []
    if others:
        flag += ' also:' + ','.join(str(base_line(x)) for x in others)
    return frames[i][0], frames[i][1], how, ','.join(outer), flag.strip()


def tests_of():
    out = collections.defaultdict(list)
    for p in sorted(VPR.rglob('*.vpr')):
        rel = str(p.relative_to(VPR))[:-4]
        test, _, mode = rel.rpartition('.')
        out[test].append(mode)
    return out


def all_mutant_lines():
    want = collections.defaultdict(set)
    f = symb.S / 'lane-m/all.jsonl'
    if f.is_file():
        for line in f.open():
            r = json.loads(line)
            if r['line']:
                want[(r['test'], r['mode'])].add(r['line'])
    return want


def main():
    tests = tests_of()
    want = all_mutant_lines()
    addrs = set()
    for p in VPR.rglob('*.origin'):
        for line in p.read_text().split('\n'):
            if line:
                addrs.update(line.rsplit('\t', 1)[1].split(','))
    print(f'{len(addrs)} addresses', flush=True)
    sym.resolve(addrs)
    classes = frozenset(vm.CLASSES)
    origins = collections.defaultdict(lambda: {'rows': 0, 'mapped': 0, 'user': 0, 'mutated': 0, 'how': collections.Counter(), 'func': ''})
    missing = []
    flags = collections.Counter()
    how_rows = collections.Counter()
    mutant_lines_without = []
    nrows = 0
    skipped = collections.Counter()
    with (HERE / 'origins.tsv').open('w') as out:
        out.write('test\tmode\tvpr_line\trow\torigin\tfunction\thow\tjump\tcallers\tcategory\tflag\n')
        for test in sorted(tests):
            path = symb.T / test
            reached = {}
            if path.is_file():
                case = vm.load_case(path, VPR, classes)
                if isinstance(case, str):
                    skipped[case.split(':')[0]] += 1
                elif case.expected:
                    targets, measures = vm.row_targets(case, classes, 'expected')
                    hit = set(targets) | set(vm.exhale_rows(case.lines, targets)) | set(measures or [])
                    reached[case.mode] = hit
            else:
                skipped['no test file'] += 1
            for mode in sorted(tests[test]):
                base = VPR / f'{test}.{mode}.vpr'
                lines = base.read_text().split('\n')
                rows = vm.parse_map(Path(str(base) + '.map').read_text())
                mapped = collections.defaultdict(list)
                for m in rows:
                    mapped[m.vpr_line].append(m.category)
                o = Path(str(base) + '.origin')
                rec = records(o) if o.is_file() else {}
                wanted = want.get((test, mode), set())
                picked = {n for n, s in enumerate(lines, start=1) if CHECK.match(s) and not NOCLAUSE.match(s)}
                for n in sorted(picked | wanted):
                    s = lines[n - 1] if n <= len(lines) else ''
                    m = CHECK.match(s)
                    keyword = m.group(1) if m else 'other'
                    cats = mapped.get(n, [])
                    user = [c for c in cats if c != 'internal']
                    r = origin_of(rec[n], keyword) if n in rec else None
                    if r is None:
                        if cats or n in wanted or keyword == 'exhale':
                            missing.append((test, mode, n, keyword, ','.join(cats), s.strip()[:120]))
                        else:
                            flags['prelude/declaration row without a map entry or an origin'] += 1
                        continue
                    line, func, how, outer, flag = r
                    jump = jump_of(lines, n) if keyword == 'exhale' else ''
                    nrows += 1
                    how_rows[how] += 1
                    if flag:
                        flags[flag.split()[0].split(':')[0]] += 1
                    line = base_line(line)
                    key = (line, jump)
                    e = origins[key]
                    e['rows'] += 1
                    e['func'] = func
                    e['how'][how] += 1
                    e['mapped'] += bool(cats)
                    e['user'] += bool(user) or keyword == 'exhale'
                    e['mutated'] += n in reached.get(mode, ()) or n in wanted
                    out.write(f'{test}\t{mode}\t{n}\t{keyword}\tlower.cpp:{line}\t{func}\t{how}\t{jump}\t{outer}\t{user[0] if user else (cats[0] if cats else "")}\t{flag}\n')
    with (HERE / 'origins-missing.tsv').open('w') as f:
        for row in missing:
            f.write('\t'.join(map(str, row)) + '\n')
    lines_all = sorted({k[0] for k in origins})
    with (HERE / 'origins-by-line.tsv').open('w') as f:
        f.write('origin\tjump\tfunction\thow\trows\trows_mapped\trows_user\trows_mutated\n')
        for (line, jump), e in sorted(origins.items()):
            f.write(f"lower.cpp:{line}\t{jump}\t{e['func']}\t{e['how'].most_common(1)[0][0]}\t{e['rows']}\t{e['mapped']}\t{e['user']}\t{e['mutated']}\n")
    with (HERE / 'origins-count.txt').open('w') as f:
        f.write(f'tests {len(tests)}; rows with an origin {nrows}; rows without (listed in origins-missing.tsv) {len(missing)}\n')
        f.write(f'skipped by load_case (no mutated row for them): {dict(skipped)}\n')
        f.write(f'origin lines {len(lines_all)}; (line, jump) pairs {len(origins)}\n')
        by_how = collections.Counter(e['how'].most_common(1)[0][0] for e in origins.values())
        f.write(f'origins by kind (the commonest kind of each pair): {dict(by_how)}\n')
        f.write(f'rows by kind: {dict(how_rows)}\n')
        f.write(f'flags: {dict(flags)}\n')
        user = {k: e for k, e in origins.items() if e['user']}
        nomut = {k: e for k, e in user.items() if not e['mutated']}
        f.write(f'origins with a row of a user category (or an exhale): {len(user)}; of them reached by no mutated row: {len(nomut)}\n')
        f.write(f'origins with only internal or unmapped rows (never mutated): {len(origins) - len(user)}\n')
    with (HERE / 'origins-unreached.tsv').open('w') as f:
        for (line, jump), e in sorted(origins.items()):
            if e['user'] and not e['mutated']:
                f.write(f"lower.cpp:{line}\t{jump}\t{e['func']}\t{e['how'].most_common(1)[0][0]}\t{e['rows']}\t{BASE[line - 1].strip()[:100]}\n")
    print((HERE / 'origins-count.txt').read_text())


main()
