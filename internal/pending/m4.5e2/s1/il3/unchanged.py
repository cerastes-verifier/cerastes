import os, re, sys, collections
d = sys.argv[1]
pat = re.compile(r"^(?:in `[^`]*`: )?(reads|writes) (?:`([^`]*)`|the object the pointer points to) without owning it: the object it points to may have ended$")
c = collections.Counter(); ex = {}
for f in sorted(os.listdir(d)):
    if not f.endswith('.map'): continue
    for line in open(os.path.join(d, f), encoding='utf-8', errors='replace'):
        p = line.rstrip('\n').split('\t')
        if len(p) >= 7 and p[2] == 'permission' and pat.match(p[6]):
            m = pat.match(p[6]); k = (m.group(1), m.group(2) or '<anon>')
            c[k] += 1; ex.setdefault(k, f)
print(len(c), sum(c.values()))
for k, n in c.most_common(): print(n, k, ex[k])
