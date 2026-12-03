import os, re, sys, collections
d = sys.argv[1]
c = collections.Counter(); ex = {}
for f in sorted(os.listdir(d)):
    if not f.endswith('.map'): continue
    for line in open(os.path.join(d, f), encoding='utf-8', errors='replace'):
        p = line.rstrip('\n').split('\t')
        if len(p) >= 7 and 'one past the end of its object' in p[6]:
            m = re.sub(r'^in `[^`]*`: ', 'in F: ', p[6])
            c[m] += 1; ex.setdefault(m, f)
for m, n in c.most_common():
    print(n, m, '   <-', ex[m])
