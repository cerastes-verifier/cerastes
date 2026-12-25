import sys, re, collections, os
# which fields stand under `acc(...)` inside the body of a `forall` (a quantified permission) in the kept Viper of a tree
root = sys.argv[1]
cnt = collections.Counter(); ex = {}
for d, _, fs in os.walk(root):
    for f in fs:
        if not f.endswith('.vpr'): continue
        p = os.path.join(d, f)
        for line in open(p, errors='replace'):
            for m in re.finditer(r'\bforall\b', line):
                i = m.end(); depth = 0; j = i
                while j < len(line):
                    c = line[j]
                    if c == '(': depth += 1
                    elif c == ')':
                        depth -= 1
                        if depth < 0: break
                    j += 1
                body = line[i:j]
                for a in re.finditer(r'acc\(', body):
                    k = a.end(); dd = 1
                    while k < len(body) and dd > 0:
                        if body[k] == '(': dd += 1
                        elif body[k] == ')': dd -= 1
                        k += 1
                    inner = body[a.end():k-1]
                    fm = re.search(r'\)\.([A-Za-z_0-9]+)\s*(,|$)', inner)
                    name = fm.group(1) if fm else ('PRED:' + inner.split('(')[0])
                    if name not in ('v_int', 'd_int') and not name.startswith('v_') and not name.startswith('d_'):
                        cnt[name] += 1; ex.setdefault(name, p)
                    elif name.startswith('v_ptr'):
                        cnt['v_ptr*'] += 1; ex.setdefault('v_ptr*', p)
for k, v in cnt.most_common(12): print(v, k, ex[k])
