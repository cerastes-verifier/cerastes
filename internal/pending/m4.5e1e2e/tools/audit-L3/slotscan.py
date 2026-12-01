# usage: python3 -B slotscan.py <dir>...: element-slot locals `t := loc(block_of(Y), offset_of(Y) + e)` whose Y is the decay local of a global (`Y := loc(GB_g(), 0)`), by the kind of g in program_start (audit L3)
import sys, re, collections
from pathlib import Path
c = collections.Counter(); ex = {}
for d in sys.argv[1:]:
    for f in Path(d).rglob("*.vpr"):
        if f.name.startswith("._"): continue
        try: t = f.read_text()
        except Exception: continue
        if "GB_" not in t or "offset_of(" not in t: continue
        decay = dict(re.findall(r"^\s*(\w+) := loc\((GB_[\w$']+)\(\), 0\)\s*$", t, re.M))
        if not decay: continue
        for x, y, e in re.findall(r"^\s*(\w+) := loc\(block_of\((\w+)\), offset_of\(\2\) \+ ([\w$']+)\)\s*$", t, re.M):
            if y not in decay: continue
            g = decay[y]
            mem = set(re.findall(r"member\(loc\(" + re.escape(g) + r"\(\), k\), (\d+)\)", t))
            two = bool(re.search(r"\{ loc\(member\(loc\(" + re.escape(g) + r"\(\), k\), 0\), j\) \}", t))
            lens = re.search(r"\{ loc\(" + re.escape(g) + r"\(\), k\) \}[^\n]*len\(member\(", t)
            kind = "no length facts (array of scalars?)" if not lens else ("matrix-like (only member 0, two-binder rows)" if mem == {"0"} and two else "array of structures")
            c[kind] += 1; ex.setdefault(kind, f"{f}: {x} := loc(block_of({y}), offset_of({y}) + {e})  [{g}]")
for k, n in c.items(): print(f"{n:6} {k}\n       e.g. {ex[k]}")
if not c: print("no slot local rooted at a global's decay local")
