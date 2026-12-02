import sys
sys.path.insert(0, "scripts")
import lint_viper as L
rel = sys.argv[1]
text = open(f"scripts/testdata/{rel}.vpr").read(); mp = open(f"scripts/testdata/{rel}.vpr.map").read()
lines = text.split("\n")
st = next(i for i, l in enumerate(lines) if l.startswith("method program_start"))
en = next((i for i in range(st+1, len(lines)) if lines[i].startswith("method ")), len(lines))
root, old, new = sys.argv[2:5]
n = 0
for i in range(st, en):
    if root in lines[i] and lines[i].lstrip().startswith("ensures"):
        a = lines[i]
        lines[i] = a.replace(f"(member(loc({root}(), 0), 1)) == {old}", f"(member(loc({root}(), 0), 1)) == {new}").replace(f"(k < {old})", f"(k < {new})")
        n += a != lines[i]
print("edited", n)
for p in L.lint_vpr("\n".join(lines), mp, "t.vpr", "t.vpr.map"):
    if "decreases" in p: continue
    print(p[:260])
