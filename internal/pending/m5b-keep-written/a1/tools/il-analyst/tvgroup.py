#!/usr/bin/env python3
"""tvgroup.py TSV... : group tv.py's rows.  Key: ck kind, type class (integer kinds joined), flags (without
null_pointer_constant_ruled_out, which is shown as a share), position class, holder (where the constant is referenced
from), source-text class of its range when it is one line.  Prints a Markdown table with counts, files and examples."""
import collections, re, sys

INTS = re.compile(r'^u?(int|long|longlong|short|__int128_t|__uint128_t)$')


def coarse(t):
    return 'integer' if INTS.match(t) else t


def key_of(f):
    ck, ty, flags, pos, hold, ops, tc = f[3], coarse(f[4]), f[5], f[6], f[7], f[8], f[9]
    fl = [x for x in flags.split(',') if x and x != 'null_pointer_constant_ruled_out']
    if ck == 'ck_template_param':
        return None
    return (ck, ty, ','.join(fl), pos, hold, tc if ck not in ('ck_aggregate', 'ck_designator') else '-')


def main():
    g = collections.OrderedDict()
    fails = []
    for fn in sys.argv[1:]:
        for line in open(fn, errors='replace'):
            f = line.rstrip('\n').split('\t')
            if f[0] == 'FAIL':
                fails.append(f[1:])
                continue
            if f[0] != 'K':
                continue
            k = key_of(f)
            if k is None:
                continue
            e = g.get(k)
            if e is None:
                e = g[k] = {'n': 0, 'files': set(), 'ex': [], 'npc': 0, 'ops': collections.Counter(),
                            'vals': collections.Counter()}
            e['n'] += 1
            e['files'].add(f[1])
            if 'null_pointer_constant_ruled_out' in f[5]:
                e['npc'] += 1
            for o in f[8].split(','):
                e['ops'][o] += 1
            e['vals'][f[11][:12]] += 1
            name = f[1].split('/tests/')[-1].split('/doc/')[-1]
            ex = '%s:%s' % (name, f[12].split(':')[1] if ':' in f[12] else '?')
            if len(e['ex']) < 2 and not any(x.split(':')[0] == name for x in e['ex']):
                e['ex'].append(ex + (' `%s`' % f[10].replace('|', '\\|') if f[10] else ''))
    print('| # | ck | type | flags | pos | holder | text | constants | files | npcro | operations (top) | examples |')
    print('|---|---|---|---|---|---|---|---|---|---|---|---|')
    for i, (k, e) in enumerate(sorted(g.items(), key=lambda kv: (kv[0][0], kv[0][4], kv[0][3], -kv[1]['n'])), 1):
        ops = ' '.join('%s:%d' % (a or '-', n) for a, n in e['ops'].most_common(3))
        print('| %d | %s | %s | %s | %s | %s | %s | %d | %d | %d | %s | %s |' % (
            i, k[0][3:], k[1], k[2] or '-', k[3], k[4], k[5], e['n'], len(e['files']), e['npc'], ops,
            '; '.join(e['ex'])))
    print('\n%d groups; %d failures' % (len(g), len(fails)))
    for x in fails:
        print('FAIL', x[0], x[1], x[2][:200])


if __name__ == '__main__':
    main()
