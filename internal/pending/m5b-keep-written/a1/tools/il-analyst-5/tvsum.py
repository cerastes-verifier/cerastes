#!/usr/bin/env python3
"""tvsum.py TSV [--test-headers] : groups tv2.py's output.  C1 and ARR by (reason, ck, type, holders, ops); TXT by
verdict (and macro name/value); CNT totals.  With the tests' headers, each group says how many of its files expect
`verified`."""
import collections, re, sys

W = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/'


def expects(path, cache={}):
    if path not in cache:
        kinds = set()
        try:
            for line in open(path, errors='replace'):
                s = line.strip()
                if not s:
                    continue
                if not s.startswith('//'):
                    break
                m = re.match(r'//\s*expect:\s*(\S+)\s*(\S*)', s)
                if m:
                    kinds.add(m.group(1) if m.group(1) != 'error' else 'error:' + m.group(2))
        except OSError:
            kinds.add('?')
        cache[path] = ','.join(sorted(kinds))
    return cache[path]


def short(p):
    return p.replace(W, '')


def main():
    c1 = collections.OrderedDict()
    arr = collections.OrderedDict()
    txt = collections.OrderedDict()
    cnt = collections.Counter()
    other = []
    dm = collections.defaultdict(set)
    runs = 0
    for line in open(sys.argv[1], errors='replace'):
        f = line.rstrip('\n').split('\t')
        k = f[0]
        if k == 'RUN':
            runs += 1
        elif k == 'CNT':
            cnt[f[3]] += int(f[4])
        elif k == 'C1':
            # C1 path mode where reason ck type origin flags holders ops text where value routine
            key = (f[3], f[4], f[5], f[6], f[8], f[9], f[10])
            add(c1, key, f, f[1], f[11], f[12])
        elif k == 'ARR':
            key = (f[3], f[4], f[5])
            add(arr, key, f, f[1], f[6], f[7])
        elif k == 'TXT':
            v = f[3]
            key = (v, f[4], f[5], f[7] if v.startswith('macro:') or v.startswith('BAD') else '')
            add(txt, key, f, f[1], f[8], f[9])
        elif k in ('M4', 'FAIL', 'D', 'PAREN'):
            other.append(f)
        elif k == 'Dm':
            dm[(f[3], f[4][:60], f[5], f[6])].add(f[1])
    print('runs', runs)
    print('\n== totals')
    for k, v in sorted(cnt.items()):
        print(' ', k, v)
    print('\n== Dm (macro-context definition nodes): %d distinct' % len(dm))
    for k, v in sorted(dm.items(), key=str)[:200]:
        print('  ', k, len(v), sorted(v)[0].replace(W, ''))
    print('\n== M4 / FAIL / D / PAREN:', len(other))
    for x in other[:30]:
        print(' ', '\t'.join(short(y) for y in x)[:300])
    for name, d in (('C1', c1), ('ARR', arr), ('TXT', txt)):
        print('\n== %s: %d groups' % (name, len(d)))
        for key, e in sorted(d.items(), key=lambda kv: (kv[0][0], -kv[1]['n'])):
            ver = sum(1 for p in e['files'] if 'verified' in expects(p))
            print('-', ' | '.join(str(x) for x in key))
            print('    constants/lines=%d files=%d verified-files=%d' % (e['n'], len(e['files']), ver))
            for x in e['ex']:
                print('     ', x[:250])


def add(d, key, f, path, text, where):
    e = d.get(key)
    if e is None:
        e = d[key] = {'n': 0, 'files': set(), 'ex': []}
    e['n'] += 1
    e['files'].add(path)
    ex = '%s [%s] %s `%s`' % (short(path), expects(path), where, text.strip()[:90])
    if len(e['ex']) < 3 and not any(x.startswith(short(path) + ' ') for x in e['ex']):
        e['ex'].append(ex)


if __name__ == '__main__':
    main()
