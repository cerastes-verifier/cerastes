"""Which function bodies each main reaches (coverage of the original), so that an annotation's mutant counts as run
when its function is executed (a contract line itself has no gcov count)."""
import json, shutil, tempfile, re
from pathlib import Path
import exec as ex
import load, run_contracts as rc
import mutate as mu

out = {}
for t in load.survivors():
    s = t[1]
    rel = str(s.path.relative_to(load.TREE))
    if rel in out or not rc.has_main(s.source):
        continue
    d = Path(tempfile.mkdtemp(dir=ex.TMP))
    extra = ["-iquote", str(s.path.parent)]
    if load.rt.SYSTEM_FIXTURE_OPTION in s.verify_options:
        extra += ["-isystem", str(load.rt.SYSTEM_FIXTURE_DIR)]
    cov = ex.coverage(s, extra, d) or {}
    out[rel] = cov
    shutil.rmtree(d, ignore_errors=True)
json.dump(out, open(ex.RUN / "cov.json", "w"))
print(len(out), sum(bool(v) for v in out.values()))
