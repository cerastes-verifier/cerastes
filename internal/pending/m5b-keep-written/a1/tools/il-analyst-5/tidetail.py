#!/usr/bin/env python3
"""tidetail.py LIST [--new BIN]: for each file of LIST (path, mode, options), both displays again, and the difference as
records: a record is its lines with addresses blanked; records only in one display are paired by kind, name and position
and the keys that differ are counted.  Prints per file: the pairs by (kind, keys), unpaired records by kind, and any pair
whose position lines differ."""
import collections, os, re, sys, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ti, tv2

HDR = re.compile(r'^(file|func)-scope ([a-z0-9\-]+)@X$', re.M)


def records(text):
    text = ti.ADDR.sub('@X', ti.normalize(text))
    out = []
    for chunk in re.split(r'\n(?=(?:file|func)-scope [a-z0-9\-]+@X\n)', text):
        out.append(chunk.strip('\n'))
    return out


def fields(rec):
    d = collections.OrderedDict()
    top = ''
    for l in rec.split('\n')[1:]:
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


def sig(rec):
    """(kind, name, position, value): what pairs a removed record with an added one."""
    kind = rec.split('\n', 1)[0].split('@')[0]
    f = fields(rec)

    def g(k):
        return ' '.join(f.get(k, []))
    return (kind, g('source_corresp.name')[-40:], g('source_corresp.decl_position.seq') or g('position.seq'),
            g('source_corresp.decl_position.column') or g('position.column'),
            g('integer_value') or g('value') or g('float_value'), g('type')[-30:])


def main():
    new = ti.NEWFE
    if '--new' in sys.argv:
        new = sys.argv[sys.argv.index('--new') + 1]
    L = [tuple((l.split('\t') + ['', ''])[:3]) for l in open(sys.argv[1]).read().splitlines() if l]
    tmp = tempfile.mkdtemp(dir=tv2.TMP)
    try:
        for i in range(0, len(L), 4):
            batch = L[i:i + 4]
            o = ti.gdb_batch(tmp, ti.PINFE, batch, 'o')
            n = ti.gdb_batch(tmp, new, batch, 'n')
            for j, (path, mode, extra) in enumerate(batch):
                a = records(open(o[j][0], errors='replace').read())
                b = records(open(n[j][0], errors='replace').read())
                os.unlink(o[j][0])
                os.unlink(n[j][0])
                ca, cb = collections.Counter(a), collections.Counter(b)
                gone = list((ca - cb).elements())
                came = list((cb - ca).elements())
                bysig = collections.defaultdict(list)
                for r in came:
                    bysig[sig(r)].append(r)
                pairs = collections.Counter()
                unp_gone = collections.Counter()
                moved = []
                left = []
                for r in gone:
                    c = bysig.get(sig(r))
                    if c:
                        s = c.pop()
                        fa, fb = fields(r), fields(s)
                        keys = tuple(sorted(k for k in set(fa) | set(fb) if fa.get(k) != fb.get(k)))
                        pairs[(sig(r)[0].split()[1], keys)] += 1
                        if any(k.endswith(('.seq', '.column', 'position')) or k in ('seq', 'column') for k in keys):
                            moved.append((sig(r), keys))
                    else:
                        left.append(r)
                # second pairing by kind, position and value only (a type text or name may differ)
                loose = collections.defaultdict(list)
                for v in bysig.values():
                    for r in v:
                        s = sig(r)
                        loose[(s[0].split()[1], s[2], s[3], s[4])].append(r)
                for r in left:
                    s = sig(r)
                    c = loose.get((s[0].split()[1], s[2], s[3], s[4]))
                    if c:
                        t = c.pop()
                        fa, fb = fields(r), fields(t)
                        keys = tuple(sorted(k for k in set(fa) | set(fb) if fa.get(k) != fb.get(k)))
                        pairs[(s[0].split()[1] + '~', keys)] += 1
                    else:
                        unp_gone[s[0].split()[1]] += 1
                unp_came = collections.Counter(sig(r)[0].split()[1] for v in loose.values() for r in v)
                print('==', path.split('m5b-keep-written/')[-1], mode, 'records pin', len(a), 'new', len(b))
                for k, v in pairs.most_common():
                    print('   pair %d %s %s' % (v, k[0], ','.join(k[1])[:220]))
                if unp_gone:
                    print('   only in pin:', dict(unp_gone))
                if unp_came:
                    print('   only in new:', dict(unp_came))
                if moved:
                    print('   MOVED POSITION:', len(moved), moved[:3])
                sys.stdout.flush()
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
