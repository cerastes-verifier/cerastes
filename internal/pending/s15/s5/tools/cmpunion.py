"""cmpunion.py <base vpr> <c7 vpr> <c7 vpr-tail>: base against the union of two regeneration trees of one binary, byte for byte."""
import filecmp, os, sys
base, one, two = sys.argv[1:]
def walk(r):
    d = {}
    for x, _, fs in os.walk(r):
        for f in fs:
            if f not in ("MANIFEST", ".regen.lock"):
                p = os.path.join(x, f)
                d[os.path.relpath(p, r)] = p
    return d
B, A, C = walk(base), walk(one), walk(two)
both = sorted(set(A) & set(C))
twice = [k for k in both if not filecmp.cmp(A[k], C[k], False)]
U = {**A, **C}
differ = [k for k in B if k in U and any(not filecmp.cmp(B[k], t[k], False) for t in (A, C) if k in t)]
man = [l for l in open(os.path.join(one, "MANIFEST")).read().split("\n")[1:] if l]
missing = [l for l in man if l not in U]
print(f"base {len(B)} files, new {len(U)} files; compared {len(set(B) & set(U))}, differ {len(differ)}; only base {len(set(B) - set(U))}; "
      f"only new {len(set(U) - set(B))}; manifest {len(man)} .vpr, not yet written {len(missing)}; in both runs {len(both)}, unequal {len(twice)}")
for k in (differ + twice)[:20]:
    print("  differs", k)
for k in sorted(set(B) - set(U))[:8]:
    print("  only base", k)
