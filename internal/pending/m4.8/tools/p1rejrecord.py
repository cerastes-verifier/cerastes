"""rejrecord.py <checkout> <rej-out> <out-file>: the record that scripts/rejections.py writes (test, mode, tag, line), derived with that script's own
evaluate() and render() from the raw outputs that rejtexts.py captured, so that the runs are made once. Exit 1 on a failing run; the file is then not written."""
import re, sys
from pathlib import Path
checkout, out, record = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(sys.argv[3]).resolve()
bindir = Path(sys.argv[4]).resolve()
sys.path.insert(0, str(checkout / "scripts"))
import rejections as rj
import run_tests as rt
runs, notes, failures = rj.collect()
env = rt.load_env()
registry = rt.load_registry(env)
results = []
for run in runs:
    f = out / (rt.rel(run.path).replace("/", "__") + "." + run.mode + ".txt")
    head, code, rest = f.read_text().split("\n", 2)
    stdout, stderr = rest.split("\n---stderr---\n", 1)
    proc = rt.ToolRun(int(code.split()[-1]), stdout, stderr)
    res = rj.evaluate(run, proc, registry)
    if res.failure:
        # the capture reads in text mode (a lone carriage return becomes a line end): this run again, as rejections.py makes it
        res = rj.execute(run, bindir, env, registry, rt.VERIFY_TIMEOUT_S)
        print("run again:", rt.rel(run.path), run.mode)
    results.append(res)
bad = failures + [r.failure for r in results if r.failure]
for b in bad[:20]:
    print("FAILING", b[:300])
if bad:
    # --keep-failures: a run that the record's script cannot read stands in the record as `<not-a-rejection>`, so that the comparison shows it
    if failures or "--keep-failures" not in sys.argv:
        sys.exit(1)
    for r in results:
        if r.failure:
            r.lines = [(rt.rel(r.run.path), r.run.mode, "<not-a-rejection>", 0, "")]
lines = rj.render(results)
rj.write_record(record, lines)
for l in rj.counts(results):
    print(l)
print("mismatches with the headers:", sum(1 for r in results if r.mismatch))
