#!/usr/bin/env python3
"""dups.py LIST: for each file, the constants as a multiset (content, unshared copies counted) by both front ends."""
import collections, os, re, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ti, ti4, tv2
L = [tuple((l.split('\t') + ['', ''])[:3]) for l in open(sys.argv[1]).read().splitlines() if l]
tmp = tempfile.mkdtemp(dir=tv2.TMP)
for i in range(0, len(L), 4):
    b = L[i:i + 4]
    o = ti.gdb_batch(tmp, ti.PINFE, b, 'o')
    n = ti.gdb_batch(tmp, ti.NEWFE, b, 'n')
    for j, (path, mode, extra) in enumerate(b):
        cnt = []
        texts = {}
        for r in (o, n):
            recs = ti4.chunks(open(r[j][0], errors='replace').read())
            other, consts, t = ti4.normalize(recs)
            texts.update(t)
            body = {a: (k, x) for k, a, x in recs}
            memo = {}

            def ch(a, d=0):
                if a in memo:
                    return memo[a]
                memo[a] = 'cycle'
                import hashlib
                x = re.sub(r'^next:[^\n]*\n?', '', body[a][1], flags=re.M)

                def sub(m):
                    if m.group(1) == 'constant' and m.group(2) in body and d < 40:
                        return 'const#' + ch(m.group(2), d + 1)
                    return '@' + m.group(1)
                h = hashlib.sha1(ti4.INNER.sub('@X', ti4.REF.sub(sub, x)).encode()).hexdigest()[:16]
                memo[a] = h
                return h
            cnt.append(collections.Counter(ch(a) for k, a, x in recs if k == 'constant'))
            os.unlink(r[j][0])
        extra_n = cnt[1] - cnt[0]
        gone = cnt[0] - cnt[1]
        kinds = collections.Counter()
        ex = []
        for h, k in extra_n.items():
            t = texts.get(h, '')
            ck = re.search(r'^kind: +(\S+)', t, re.M)
            val = re.search(r'^(?:value|integer_value|float_value): +(.*)', t, re.M)
            kinds[ck.group(1) if ck else '?'] += k
            ex.append((val.group(1)[:30] if val else '', k))
        print('==', path.split('m5b-keep-written/')[-1], mode, 'new copies', dict(kinds), ex[:4], 'gone', sum(gone.values()))
        sys.stdout.flush()
