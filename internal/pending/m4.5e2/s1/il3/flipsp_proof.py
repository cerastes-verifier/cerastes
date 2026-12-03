# Flips P proof over the VIR self-test output (instance 3).  usage: flipsp_proof.py OLD NEW
import os, re, sys, collections
old, new = sys.argv[1], sys.argv[2]
clause = re.compile(r", or (`[^`]*`|the pointer) may be one past the end of its object$")
def files(d):
    return {os.path.relpath(os.path.join(r, f), d) for r, _, fs in os.walk(d) for f in fs}
fo, fn = files(old), files(new)
print("only in old:", sorted(fo - fn)[:10], len(fo - fn))
print("only in new:", len(fn - fo))
changed_files, changed_lines, bad = 0, 0, []
ptrs = collections.Counter()
nonmap = []
for f in sorted(fo & fn):
    a = open(os.path.join(old, f), 'rb').read()
    b = open(os.path.join(new, f), 'rb').read()
    if a == b:
        continue
    changed_files += 1
    if not f.endswith('.map'):
        nonmap.append(f)
        continue
    la = a.decode('utf-8', 'replace').split('\n')
    lb = b.decode('utf-8', 'replace').split('\n')
    if len(la) != len(lb):
        bad.append((f, 'line count'))
        continue
    for i, (x, y) in enumerate(zip(la, lb), 1):
        if x == y:
            continue
        changed_lines += 1
        m = clause.search(y)
        if not m or clause.sub('', y) != x:
            bad.append((f, i, x, y))
            continue
        # the clause is at the end of field 7 (a tab-separated map line)
        fields = y.split('\t')
        if len(fields) < 7 or fields[2] != 'permission' or not clause.search(fields[6]):
            bad.append((f, i, 'not a permission row field 7', y))
        ptrs[m.group(1)] += 1
print("changed files:", changed_files, " changed lines:", changed_lines)
print("changed non-.map files:", nonmap)
print("lines failing the inverse rule:", len(bad))
for b in bad[:20]:
    print(b)
print("clause pointer spellings:", ptrs.most_common(40))
