import sys, re
def load(p):
    d = {}
    for l in open(p):
        l = l.rstrip("\n"); m = re.match(r"([A-Za-z_][A-Za-z0-9_]*)(\([^)]*\))?\s?(.*)", l)
        if m: d[m.group(1)] = re.sub(r"\s+", "", (m.group(2) or "") + " " + m.group(3))
    return d
a, b = load(sys.argv[1]), load(sys.argv[2]); pat = re.compile(sys.argv[3]); n = int(sys.argv[4]) if len(sys.argv) > 4 else 12
only_a = sorted(k for k in a if k not in b and pat.match(k)); only_b = sorted(k for k in b if k not in a and pat.match(k))
diff = sorted(k for k in a if k in b and a[k] != b[k] and pat.match(k))
print(f"  only left {len(only_a)}, only right {len(only_b)}, other value {len(diff)}")
if only_a: print("   only left:", " ".join(only_a[:n]))
if only_b: print("   only right:", " ".join(only_b[:n]))
if diff: print("   other value:", " ".join(f"{k}[{a[k]}|{b[k]}]" for k in diff[:n]))
