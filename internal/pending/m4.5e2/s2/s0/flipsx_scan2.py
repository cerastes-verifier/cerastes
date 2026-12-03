#!/usr/bin/env python3
"""Flips X's expected list (read-only; run on the box host with nice).

usage: flipsx_scan.py <regen dir> <tests root> <out.tsv> <borderline.tsv>

For every kept .vpr under <regen dir>, find
  - call sites (in method bodies that are not __wf) of a callee method whose head carries a
    `// cerastes:struct-types` witness naming a formal at an argument position of the call
    (kind: user = bodied user function, bodiless = a callee with no body that is not a heap view,
     heap = f_malloc/f_calloc/f_free/f_realloc/f_aligned_alloc/f_free_* views),
  - return sites: in a bodied method whose head witness names `res`, each `res := ...` line.
The C line of a site comes from the .map (entries of that vpr line, or for a return the entries
between the `res :=` line and the next `goto l_end`).  Tag (i) is the test's outcome from its
`// expect:` header, tag (ii) whether an expected `error` row's line is one of the site lines.
"""
import os
import re
import sys
import statistics

regen, root, out_path, border_path = sys.argv[1:5]

HEAP = re.compile(r'^f_(malloc|calloc|free|realloc|aligned_alloc|free_sized|free_aligned_sized|vlibc_\w+)__')
CALL = re.compile(r'\b(f_[A-Za-z0-9_]+)\(')
HEAD = re.compile(r'^method (\w+)\((.*?)\)(?: returns \((.*?)\))?(?: //.*cerastes:struct-types (.*))?$')


def parse_header(path):
    expects = []
    modes = []
    with open(path, errors='replace') as f:
        for line in f:
            if not line.startswith('//'):
                break
            m = re.match(r'// expect: (\S+)(?: (\S+))?(?: (\S+))?(?: @ L(\d+))?', line)
            if m and line.startswith('// expect:'):
                kind = m.group(1)
                if kind in ('error', 'rejected'):
                    mm = re.match(r'// expect: (error|rejected) (\S+) @ L(\d+)', line)
                    if mm:
                        expects.append((mm.group(1), mm.group(2), int(mm.group(3))))
                else:
                    expects.append((kind, '', 0))
            m = re.match(r'// mode: (.*)', line)
            if m:
                modes += [x.strip() for x in m.group(1).split(',')]
    return expects, modes


def outcome(expects):
    kinds = {e[0] for e in expects}
    if 'error' in kinds:
        return 'must-fail'
    if 'rejected' in kinds:
        return 'rejected'
    if 'verified' in kinds:
        return 'verified'
    return 'other:' + ','.join(sorted(kinds))


def read_map(path):
    m = {}
    try:
        with open(path, errors='replace') as f:
            for line in f:
                p = line.rstrip('\n').split('\t')
                if len(p) < 6:
                    continue
                try:
                    m.setdefault(int(p[0]), []).append((p[2], p[3], int(p[4])))
                except ValueError:
                    pass
    except FileNotFoundError:
        pass
    return m


def scan(vpr_path, map_path, test_path):
    with open(vpr_path, errors='replace') as f:
        lines = f.read().split('\n')
    mp = read_map(map_path)
    # pass 1: method heads and whether they have a body
    methods = {}
    cur = None
    for i, l in enumerate(lines, 1):
        if l.startswith('method '):
            m = HEAD.match(l)
            if not m:
                cur = None
                continue
            name, params, rets, wit = m.groups()
            formals = [p.split(':')[0].strip() for p in params.split(',')] if params.strip() else []
            struct = {}
            if wit:
                for w in wit.split():
                    if '=' in w:
                        k, v = w.split('=', 1)
                        struct[k] = v
            cur = {'name': name, 'formals': formals, 'struct': struct, 'body': False,
                   'start': i, 'end': None}
            methods[name] = cur
        elif l == '{' and cur is not None:
            cur['body'] = True
        if cur is not None and (l.startswith('// ') and i != cur['start']) and cur['end'] is None and l.startswith('// C/C++') :
            cur['end'] = i
    # method extents: from head to the next head or comment banner
    heads = sorted(methods.values(), key=lambda x: x['start'])
    for k, mth in enumerate(heads):
        nxt = heads[k + 1]['start'] if k + 1 < len(heads) else len(lines) + 1
        mth['end'] = nxt - 1
    sites = []  # (kind, vpr line, c lines set, callee/desc)
    for mth in heads:
        if mth['name'].endswith('__wf') or not mth['body']:
            continue
        for i in range(mth['start'], mth['end'] + 1):
            l = lines[i - 1]
            if i == mth['start']:
                continue
            for m in CALL.finditer(l):
                callee = methods.get(m.group(1))
                if callee is None or not callee['struct']:
                    continue
                # arguments at struct positions
                args = split_args(l[m.end():])
                hit = [k for k, f in enumerate(callee['formals'])
                       if f in callee['struct'] and k < len(args)]
                if not hit:
                    continue
                if HEAP.match(callee['name']):
                    kind = 'heap'
                elif not callee['body']:
                    kind = 'bodiless'
                else:
                    kind = 'user'
                clines = {ln for (cat, fl, ln) in mp.get(i, []) if fl == test_path}
                sites.append((kind, i, clines, callee['name']))
            if l.strip().startswith('res := ') and 'res' in mth['struct']:
                j = i
                clines = set()
                while j <= mth['end'] and lines[j - 1].strip() != 'goto l_end':
                    for (cat, fl, ln) in mp.get(j, []):
                        if fl == test_path and cat in ('permission', 'postcondition', 'lifetime', 'internal'):
                            clines.add(ln)
                    j += 1
                sites.append(('ret', i, clines, mth['name']))
    return sites


def split_args(rest):
    depth = 1
    args = []
    cur = ''
    for ch in rest:
        if ch in '([':
            depth += 1
        elif ch in ')]':
            depth -= 1
            if depth == 0:
                if cur.strip() or args:
                    args.append(cur)
                break
        if ch == ',' and depth == 1:
            args.append(cur)
            cur = ''
        else:
            cur += ch
    return args


EMPTY = []


def main():
    rows = []
    tests = {}
    with open(os.path.join(regen, 'MANIFEST')) as f:
        manifest = [l.strip() for l in f if l.strip() and not l.startswith('#')]
    for rel in manifest:
        if not rel.endswith('.vpr'):
            continue
        m = re.match(r'^(.*)\.(c23|c\+\+20)\.vpr$', rel)
        if not m:
            continue
        tests.setdefault(m.group(1), []).append((m.group(2), rel))
    nfiles = 0
    for test, modes in sorted(tests.items()):
        test_path = test
        src = os.path.join(root, test)
        if not os.path.exists(src):
            continue
        expects, hdr_modes = parse_header(src)
        out = outcome(expects)
        cnt = {'user': 0, 'bodiless': 0, 'heap': 0, 'ret': 0}
        site_lines = {}  # kind -> set of C lines
        for mode, rel in modes:
            vp = os.path.join(regen, rel)
            sites = scan(vp, vp + '.map', test_path)
            seen = {}
            for kind, vl, cl, name in sites:
                if not cl:
                    EMPTY.append((test, mode, kind, name, vl))
                cnt[kind] = max(cnt[kind], 0)
                seen[kind] = seen.get(kind, 0) + 1
                site_lines.setdefault(kind, set()).update(cl)
            for k, v in seen.items():
                cnt[k] = max(cnt[k], v)
        if not any(cnt.values()):
            continue
        nfiles += 1
        srclines = open(src, errors='replace').read().split('\n')
        qret = 0
        for ln in site_lines.get('ret', ()):
            if 1 <= ln <= len(srclines) and '?' in srclines[ln - 1]:
                qret = 1
        err_rows = [(c, l) for (k, c, l) in expects if k == 'error']
        tag2 = '-'
        why = ''
        if out == 'must-fail':
            tag2 = 'no'
            hits = []
            for (c, l) in err_rows:
                for kind, lines_ in site_lines.items():
                    if l in lines_:
                        hits.append('%s@L%d(%s)' % (c, l, kind))
            if hits:
                tag2 = 'yes'
                why = ' '.join(sorted(set(hits)))
        primary = (cnt['user'] + cnt['bodiless'] + cnt['ret']) > 0
        rows.append((test, out, ','.join(sorted(m for m, _ in modes)), cnt['user'], cnt['bodiless'],
                     cnt['heap'], cnt['ret'], qret, 1 if test.startswith('tests/long/') else 0,
                     tag2, why, primary))
    hdr = 'file\toutcome\tmodes\tuser_calls\tbodiless_calls\theap_calls\tret_sites\tret_has_qmark\tlong\ttag_ii\ttag_ii_rows'
    with open(out_path, 'w') as fo, open(border_path, 'w') as fb:
        fo.write(hdr + '\n')
        fb.write(hdr + '\n')
        for r in rows:
            line = '\t'.join(str(x) for x in r[:-1])
            (fo if r[-1] else fb).write(line + '\n')
    prim = [r for r in rows if r[-1]]
    print('files with a site (primary: user, bodiless or ret):', len(prim))
    print('files with heap-view calls only (borderline):', len(rows) - len(prim))
    runs = sum(len(r[2].split(',')) for r in prim)
    print('runs (primary files x modes):', runs)
    for o in ('verified', 'must-fail', 'rejected'):
        sel = [r for r in prim if r[1] == o]
        print(o, len(sel), 'files', sum(len(r[2].split(',')) for r in sel), 'runs')
    others = [r for r in prim if r[1] not in ('verified', 'must-fail', 'rejected')]
    print('other outcome kinds:', len(others))
    mf = [r for r in prim if r[1] == 'must-fail']
    print('must-fail tag (ii) yes:', sum(1 for r in mf if r[9] == 'yes'), 'files',
          sum(len(r[2].split(',')) for r in mf if r[9] == 'yes'), 'runs')


main()
print('sites with an empty C-line set:', len(EMPTY), 'in', len({e[0] for e in EMPTY}), 'files')
import collections
print(collections.Counter(e[2] for e in EMPTY))
for e in EMPTY[:60]:
    print(e)
