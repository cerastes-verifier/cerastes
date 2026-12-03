#!/usr/bin/env python3
"""Probe (read and measure only): in-place mutants of a REAL emitted .vpr (its real .map, same line numbering), judged by the unchanged lint.
usage: mut5r.py <lint scripts dir> <real .vpr>"""
import importlib.util, re, sys
from pathlib import Path
spec = importlib.util.spec_from_file_location("lv", str(Path(sys.argv[1]) / "lint_viper.py"))
sys.path.insert(0, sys.argv[1])
lv = importlib.util.module_from_spec(spec); sys.modules["lv"] = lv; spec.loader.exec_module(lv)
f = Path(sys.argv[2]); text = f.read_text(); mp = Path(str(f) + ".map").read_text()
lines = text.splitlines()
base = set(lv.lint_vpr(text, mp, "r", "r"))
print("base problems:", len(base))
def run(label, ln, fn):
    out = list(lines); new = fn(out[ln - 1])
    if new == out[ln - 1]: print("NO CHANGE", label, ln); return
    out[ln - 1] = new
    m2 = mp
    if new.strip().startswith("//"):  # a dropped row loses its map entries too (lint_mutate's row-dropped class)
        m2 = "\n".join(x for x in mp.split("\n") if not x.startswith(f"{ln}\t")) 
    probs = lv.lint_vpr("\n".join(out) + "\n", m2, "r", "r")
    nw = [p for p in probs if p not in base]
    print(f"L{ln} [{label}]: NEW {len(nw)}" + ("  <- CLEAN (not noticed)" if not nw else ""))
    for p in nw[:2]: print("     ", p[:250])
def drop(l): return re.match(r"\s*", l).group(0) + "// dropped"
def find(pat, nth=0):
    return [i for i, l in enumerate(lines, 1) if re.search(pat, l)][nth]
