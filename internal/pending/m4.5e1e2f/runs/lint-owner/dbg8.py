import sys
sys.path.insert(0, "scripts")
import lint_viper as L
rel = sys.argv[1]; old = sys.argv[2]; new = sys.argv[3]
text = open(f"scripts/testdata/{rel}.vpr").read(); mp = open(f"scripts/testdata/{rel}.vpr.map").read()
text = text.replace(old, new)
for p in L.lint_vpr(text, mp, "t.vpr", "t.vpr.map"):
    if "decreases" in p: continue
    print(p[:330])
