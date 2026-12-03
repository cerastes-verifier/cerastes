import os, re, sys, collections, json
root = sys.argv[1]
pat = re.compile(r"^(?:in `[^`]*`: )?(reads|writes) (?:`([^`]*)`|the object the pointer points to) without owning it: the object it points to may have ended$")
files = {}   # map file -> Counter of (category-of-place, rw, ctx)
for d, _, fs in os.walk(root):
    for f in fs:
        if not f.endswith('.map'):
            continue
        p = os.path.join(d, f)
        c = collections.Counter()
        for line in open(p, encoding='utf-8', errors='replace'):
            parts = line.rstrip('\n').split('\t')
            if len(parts) < 7 or parts[2] != 'permission':
                continue
            m = pat.match(parts[6])
            if not m:
                continue
            place = m.group(2) or ''
            ctx = 'contract' if parts[6].startswith('in `') else 'body'
            if place.startswith('*') and '[' not in place:
                kind = 'star'
            elif '[' in place:
                kind = 'elem'
            elif '->' in place or '.' in place:
                kind = 'member'
            elif place == '':
                kind = 'anon'
            else:
                kind = 'other'
            c[(kind, m.group(1), ctx)] += 1
        if c:
            files[os.path.relpath(p, root)] = c
tot = collections.Counter()
for f, c in files.items():
    for k, v in c.items():
        tot[k] += v
print('map files with a row:', len(files))
for k, v in sorted(tot.items()):
    print(k, v)
# distinct sources
src = collections.defaultdict(set)
for f in files:
    s = re.sub(r'\.(c23|c\+\+20)\.vpr\.map$', '', f)
    src[s.split('/')[0]].add(s)
print({k: len(v) for k, v in src.items()})
with open(sys.argv[2], 'w') as out:
    for f in sorted(files):
        out.write(f + '\t' + ';'.join('%s/%s/%s=%d' % (k + (v,)) for k, v in sorted(files[f].items())) + '\n')
