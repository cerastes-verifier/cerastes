#!/usr/bin/env python3
"""auditor-L3: Commit 1's lint with G1 switched off in memory (`may_take` = Commit L's "any goto of the block"), over the mutants of DIR; the file on disk is not touched."""
import pathlib, sys, re, types
wt, d, outp = sys.argv[1], pathlib.Path(sys.argv[2]), sys.argv[3]
path = wt + "/scripts/lint_viper.py"
sys.path.insert(0, wt + "/scripts")
src = open(path).read()
old = '''        if not src.code[g - 1].strip().startswith("goto ") or LANDING_GOTO_RE.match(src.code[g - 1]) is not None:
            return False
        return CONTINUE_GOTO_RE.match(src.code[g - 1]) is None or any(m > g and chains[m] == chains[n] for m in exits)'''
assert src.count(old) == 1
mod = types.ModuleType("lint_viper"); mod.__file__ = path; sys.modules["lint_viper"] = mod
exec(compile(src.replace(old, '        return src.code[g - 1].strip().startswith("goto ")'), path, "exec"), mod.__dict__)
res = []
for line in (d / "list.txt").read_text().splitlines():
    mid = line.split("\t")[0]
    probs = mod.lint_vpr((d / f"{mid}.vpr").read_text(), (d / f"{mid}.vpr.map").read_text(), "x.vpr")
    res.append(f"{mid}\t{len(probs)}\t" + (re.sub(r"^x\.vpr:", "", probs[0])[:230] if probs else "CLEAN"))
pathlib.Path(outp).write_text("\n".join(res) + "\n")
