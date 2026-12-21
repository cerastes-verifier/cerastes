"""Scratch harness (auditor-ql): the lint in process, no JVM.  Never writes in the repository (run with python3 -B)."""
import sys, io
W = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6"
sys.path.insert(0, W + "/scripts")
sys.dont_write_bytecode = True
import lint_viper as lv
from pathlib import Path

def lends(text):
    """(rewritten: {line: new}, problems: [(line, why)], src after both views)"""
    src, decls, _sp, _b = lv.masked_source(text)
    probs = []
    add = lambda n, w: probs.append((n, w))
    hs = lv.lint_held_snapshots(src, decls, add)
    src1 = hs.view(src)
    p657 = list(probs)
    probs.clear()
    hl = lv.lint_held_lends(src1, decls, add)
    return hl.rewritten, list(probs), hl.view(src1), p657, src

def full(text, map_text, name="<vpr>"):
    return lv.lint_vpr(text, map_text, name, name + ".map")

def read(p):
    return lv.read_raw(Path(p))

def read_map(p):
    m = Path(str(p) + ".map")
    return lv.read_raw(m) if m.is_file() else None
