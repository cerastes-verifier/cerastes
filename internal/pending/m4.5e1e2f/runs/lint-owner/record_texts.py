#!/usr/bin/env python3
"""record_texts.py <scripts dir> <out dir>   (lint-owner scratch; run in the lane)
Runs scripts/test_lint_viper.py with lint_vpr wrapped: every (text, map) handed to the lint is dumped once (by hash) as <out>/<sha1>.vpr [+ .map],
and <out>/index.tsv says, per text, whether the lint refused it and in which test the first call happened."""
import hashlib, os, sys, unittest, importlib
from pathlib import Path
scripts = Path(sys.argv[1]).resolve(); out = Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(scripts))
import lint_viper as lv
orig = lv.lint_vpr
seen = {}
current = ["?"]
def wrapped(text, map_text, name="<vpr>", map_name=None):
    res = orig(text, map_text, name, map_name)
    h = hashlib.sha1((text + "\0" + (map_text or "")).encode()).hexdigest()[:16]
    if h not in seen:
        seen[h] = (bool(res), current[0])
        (out / f"{h}.vpr").write_text(text)
        if map_text is not None:
            (out / f"{h}.vpr.map").write_text(map_text)
    return res
lv.lint_vpr = wrapped
tl = importlib.import_module("test_lint_viper")
tl.lv.lint_vpr = wrapped
class R(unittest.TextTestResult):
    def startTest(self, test):
        current[0] = test.id(); super().startTest(test)
suite = unittest.defaultTestLoader.loadTestsFromModule(tl)
res = unittest.TextTestRunner(resultclass=R, stream=open(os.devnull, "w")).run(suite)
with open(out / "index.tsv", "w") as f:
    for h, (refused, t) in sorted(seen.items()):
        f.write(f"{h}\t{'refused' if refused else 'clean'}\t{t}\n")
print(f"tests {res.testsRun}, failures {len(res.failures)}, errors {len(res.errors)}; distinct texts {len(seen)}")
