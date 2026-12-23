import sys, time
from pathlib import Path
sys.path.insert(0, "scripts")
import lint_mutate as lm
import lint_viper as lv
lv.TOKEN_CHECK = False
S = Path(sys.argv[1])
files = [f for d in ("st", "partb", "tree") for f in sorted((S / d).rglob("*.vpr")) if "c++20" not in f.name and "\nmethod fnptr_call_" in f.read_text()]
print("files with a dispatcher:", len(files), flush=True)
t0, total, clean, skipped, done = time.time(), 0, [], [], 0
for f in files:
    if time.time() - t0 > float(sys.argv[2]):
        break
    text, mt = f.read_text(), Path(str(f) + ".map").read_text()
    lines = text.split("\n")
    ms = lm.generate(lines, frozenset({"fnptr-result-replaced"}), "contracts", mt)
    if ms and lv.lint_vpr(text, mt, "t.vpr", "t.vpr.map"):
        skipped.append(f.name)
        done += 1
        continue
    for m in ms:
        a, b = lm.apply(lines, mt, m)
        total += 1
        assert (a, b) != (text, mt), (f.name, m.desc)
        if not lv.lint_vpr(a, b, "t.vpr", "t.vpr.map"):
            clean.append((f.name, m.line, m.desc))
    done += 1
    if done % 20 == 0:
        print(done, "files", total, "mutants", len(clean), "clean", int(time.time() - t0), "s", flush=True)
print("files done", done, "of", len(files), "mutants", total, "clean", len(clean), "base not clean", skipped, flush=True)
for c in clean[:20]:
    print(c)
