#!/usr/bin/env python3
"""T-I on kw-snap-4: the completed IL display of every file by the pin's cerastes-fe and by the new one.

usage: ti4.py --list LIST --out TSV [--jobs N] [--new BIN]
Output lines: path mode SAME|DIFF|FAIL detail.  A DIFF's detail: a signature of the difference that does not depend on
which constants are shared (every reference to a constant is replaced by the constant's content; constants are compared
as a set, the other records as a multiset), and three invariants over the own files: constant positions (the set of
(position, ck, value) of constants with a position in an own file), constants that hold an expression or a scope
reference (by position), and the number of expression nodes with a position in an own file.  The residue of every DIFF is
written to DIFFS/."""
import argparse, collections, hashlib, os, re, shutil, subprocess, sys, tempfile
from multiprocessing import Pool
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ildisp, ti, tv2

A3 = tv2.A3
DIFFS = os.path.join(A3, 'ti-diffs')
HDR = re.compile(r'^(?:file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)\n', re.M)
REF = re.compile(r'(?:file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)')
DROP = re.compile(r'^(?:origin:|time_of_compilation:|Intermediate language)[^\n]*\n', re.M)


INNER = re.compile(r'@[0-9a-f]{6,}')


def chunks(text):
    text = ti.DATE.sub('DATE', ti.TIME.sub('HH:MM:SS', DROP.sub('', text)))
    out = []
    marks = list(HDR.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        out.append((m.group(1), m.group(2), text[m.end():end].strip('\n')))
    return out


def normalize(recs):
    """(multiset of non-constant records, set of constant contents, {hash: text})"""
    body = {a: (k, b) for k, a, b in recs}
    memo = {}
    texts = {}

    def chash(addr, depth=0):
        h = memo.get(addr)
        if h is not None:
            return h
        memo[addr] = 'cycle'
        k, b = body[addr]
        b = re.sub(r'^next:[^\n]*\n?', '', b, flags=re.M)

        def sub(m):
            if m.group(1) == 'constant' and m.group(2) in body and depth < 40:
                return 'const#' + chash(m.group(2), depth + 1)
            return '@' + m.group(1)

        t = INNER.sub('@X', REF.sub(sub, b))
        h = hashlib.sha1(t.encode()).hexdigest()[:16]
        texts[h] = 'constant\n' + t
        memo[addr] = h
        return h

    other = collections.Counter()
    consts = collections.Counter()
    for k, a, b in recs:
        if k == 'constant':
            consts[chash(a)] += 1
            continue

        def sub(m):
            if m.group(1) == 'constant' and m.group(2) in body:
                return 'const#' + chash(m.group(2))
            return '@' + m.group(1)

        t = k + '\n' + INNER.sub('@X', REF.sub(sub, b))
        h = hashlib.sha1(t.encode()).hexdigest()[:16]
        texts[h] = t
        other[h] += 1
    return other, consts, texts


def fields(t):
    d = collections.OrderedDict()
    top = ''
    for l in t.split('\n')[1:]:
        m = re.match(r'^( *)([A-Za-z_][\w. \-]*?):(?:\s+(.*))?$', l)
        if m:
            key = (top + '.' if m.group(1) else '') + m.group(2)
            if not m.group(1):
                top = m.group(2)
            d.setdefault(key, []).append((m.group(3) or '').strip())
        elif l.strip():
            if not l.startswith(' '):
                top = l.strip()
            elif d:
                k = next(reversed(d))
                d[k].append(l.strip())
    return d


def sig(t):
    kind = t.split('\n', 1)[0]
    f = fields(t)

    def g(k):
        return ' '.join(f.get(k, []))
    return (kind, g('source_corresp.name')[-40:], g('source_corresp.decl_position.seq') or g('position.seq'),
            g('source_corresp.decl_position.column') or g('position.column'),
            g('integer_value') or g('value') or g('float_value'))


def pair(gone, came):
    """[(kind, differing keys, count)], unpaired gone by kind, unpaired came by kind"""
    pairs = collections.Counter()
    bysig = collections.defaultdict(list)
    for t in came:
        bysig[sig(t)].append(t)
    left = []
    for t in gone:
        c = bysig.get(sig(t))
        if c:
            s = c.pop()
            fa, fb = fields(t), fields(s)
            keys = tuple(sorted(k for k in set(fa) | set(fb) if fa.get(k) != fb.get(k)))
            pairs[(t.split('\n', 1)[0], keys)] += 1
        else:
            left.append(t)
    loose = collections.defaultdict(list)
    for v in bysig.values():
        for t in v:
            s = sig(t)
            loose[(s[0], s[2], s[3])].append(t)
    gonek = collections.Counter()
    for t in left:
        s = sig(t)
        c = loose.get((s[0], s[2], s[3]))
        if c:
            u = c.pop()
            fa, fb = fields(t), fields(u)
            keys = tuple(sorted(k for k in set(fa) | set(fb) if fa.get(k) != fb.get(k)))
            pairs[(s[0] + '~', keys)] += 1
        else:
            gonek[s[0]] += 1
    camek = collections.Counter(t.split('\n', 1)[0] for v in loose.values() for t in v)
    return pairs, gonek, camek


SEQ = re.compile(r'^  decl_position\.seq: +(\d+)\n  decl_position\.column: +(\d+)$', re.M)
KIND = re.compile(r'^kind: +(\S+)$', re.M)
VAL = re.compile(r'^(?:integer_value|float_value|value): +(.*)$', re.M)
ESEQ = re.compile(r'^position\.seq: +(\d+)$', re.M)
HASX = re.compile(r'^(?:expr: +(?:file|func)-scope |  local_expr_ref: +TRUE|local_expr_ref: +TRUE)', re.M)
LOOK = ('source-file', 'seq-number-lookup-entry')
ORIGT = re.compile(r'^orig_type: +(?:file|func)-scope ', re.M)
CREF = re.compile(r'^constant: +(?:file|func)-scope constant@([0-9a-f]+)', re.M)
PCOL = re.compile(r'^position\.column: +(\d+)$', re.M)


def own_view(recs):
    """(positions of own constants, positions of own constants with an expression, number of own expression nodes);
    recs: chunks() of one display"""
    sub = []
    for k, a, b in recs:
        if k in LOOK:
            sub.append('file-scope %s@%s' % (k, a))
            sub.extend(b.split('\n'))
            sub.append('')
    u = ildisp.Unit(ildisp.parse(sub))
    pos, withe, orig = set(), set(), set()
    nodes = 0
    bare = {a for k, a, b in recs if k == 'constant' and ORIGT.search(b) and not HASX.search(b)}
    for k, a, b in recs:
        if k == 'constant':
            m = SEQ.search(b)
            if not m or not int(m.group(1)) or not u.is_own_seq(int(m.group(1))):
                continue
            f, line = u.where(int(m.group(1)))
            ck = KIND.search(b)
            v = VAL.search(b)
            key = (line, int(m.group(2)), ck.group(1) if ck else '?', v.group(1)[:60] if v else '')
            pos.add(key)
            if HASX.search(b):
                withe.add(key)
        elif k == 'expr-node':
            m = ESEQ.search(b)
            if m and u.is_own_seq(int(m.group(1))):
                nodes += 1
                c = CREF.search(b)
                if c and c.group(1) in bare:
                    f, line = u.where(int(m.group(1)))
                    col = PCOL.search(b)
                    orig.add((line, int(col.group(1)) if col else 0))
    return pos, withe, nodes, orig


def classify(a_text, b_text, name):
    xa, xb = chunks(a_text), chunks(b_text)
    oa, ca, ta = normalize(xa)
    ob, cb, tb = normalize(xb)
    gone = [ta[h] for h, n in (oa - ob).items() for _ in range(n)] + [ta[h] for h in set(ca) - set(cb)]
    came = [tb[h] for h, n in (ob - oa).items() for _ in range(n)] + [tb[h] for h in set(cb) - set(ca)]
    # unshared (or newly shared) copies of a constant whose content both displays hold
    copies = []
    for sign, x, y, t in (('+', cb, ca, tb), ('-', ca, cb, ta)):
        kinds = collections.Counter()
        vals = collections.Counter()
        for h, n in x.items():
            if h in y and n > y[h]:
                m = KIND.search(t[h])
                ck = m.group(1) if m else '?'
                kinds[ck] += n - y[h]
                v = VAL.search(t[h])
                vals[ck + ':' + (v.group(1)[:24] if v else '')] += n - y[h]
        if kinds:
            copies.append('%scopies %s %s' % (sign, dict(kinds), [k for k, _ in vals.most_common(4)]))
    pairs, gonek, camek = pair(gone, came)
    pa, ea, na, ga = own_view(xa)
    pb, eb, nb, gb = own_view(xb)
    inv = []
    if pa - pb:
        inv.append('POS-GONE=%d %s' % (len(pa - pb), sorted(pa - pb, key=str)[:3]))
    if pb - pa:
        inv.append('POS-NEW=%d %s' % (len(pb - pa), sorted(pb - pa, key=str)[:3]))
    if (ea & pa & pb) - eb:
        inv.append('EXPR-LOST=%d %s' % (len((ea & pa & pb) - eb), sorted((ea & pa & pb) - eb, key=str)[:3]))
    if gb - ga:
        inv.append('ORIGTYPE-NEW=%d %s' % (len(gb - ga), sorted(gb - ga)[:4]))
    if nb < na:
        inv.append('OWN-NODES %d->%d' % (na, nb))
    elif nb != na:
        inv.append('own-nodes+%d' % (nb - na))
    s = '%s|pairs=%s;gone=%s;came=%s' % (' '.join(copies),
        ' '.join('%s{%s}x%d' % (k[0], ','.join(k[1])[:160], v) for k, v in pairs.most_common(8)),
        dict(gonek), dict(camek))
    with open(os.path.join(DIFFS, name), 'w') as f:
        f.write(s + '\n' + ' | '.join(inv) + '\n')
        for t in gone[:40]:
            f.write('---- gone\n' + t[:1500] + '\n')
        for t in came[:40]:
            f.write('++++ came\n' + t[:1500] + '\n')
    return s, inv


def run_batch(batch):
    tmp = tempfile.mkdtemp(prefix='ti', dir=tv2.TMP)
    res = []
    try:
        olds = ti.gdb_batch(tmp, ti.PINFE, batch, 'o')
        news = ti.gdb_batch(tmp, NEWFE_G, batch, 'n')
        for i, (path, mode, extra) in enumerate(batch):
            o, n = olds.get(i), news.get(i)
            if o is None or n is None or not o[1].startswith('added=') or not n[1].startswith('added='):
                res.append([path, mode, 'FAIL', 'old=%s new=%s' % (o and o[1], n and n[1]), '', ''])
                continue
            a = open(o[0], errors='replace').read()
            b = open(n[0], errors='replace').read()
            os.unlink(o[0])
            os.unlink(n[0])
            if ti.normalize(a) == ti.normalize(b):
                res.append([path, mode, 'SAME', '', '', str(len(a))])
                continue
            h = hashlib.sha1((path + mode).encode()).hexdigest()[:10]
            name = os.path.basename(path) + '.' + mode + '.' + h + '.txt'
            s, inv = classify(a, b, name)
            res.append([path, mode, 'DIFF', s, ' | '.join(inv), name])
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return len(batch), res


def init(fe):
    global NEWFE_G
    NEWFE_G = fe


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--list', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--new', default=ti.NEWFE)
    ap.add_argument('--batch', type=int, default=6)
    a = ap.parse_args()
    os.makedirs(DIFFS, exist_ok=True)
    os.makedirs(tv2.TMP, exist_ok=True)
    jobs = []
    for line in open(a.list):
        line = line.rstrip('\n')
        if line:
            p, m, x = (line.split('\t') + ['', ''])[:3]
            jobs.append((p, m, x))
    batches = [jobs[i:i + a.batch] for i in range(0, len(jobs), a.batch)]
    done = 0
    mark = 0
    with Pool(a.jobs, initializer=init, initargs=(a.new,), maxtasksperchild=20) as pool, open(a.out, 'w') as out:
        for n, res in pool.imap_unordered(run_batch, batches, chunksize=1):
            for r in res:
                out.write('\t'.join(x.replace('\t', ' ').replace('\n', ' ') for x in r) + '\n')
            out.flush()
            done += n
            if done // 1000 > mark:
                mark = done // 1000
                print(done, '/', len(jobs), file=sys.stderr, flush=True)
    print('done', done, file=sys.stderr)


if __name__ == '__main__':
    main()
