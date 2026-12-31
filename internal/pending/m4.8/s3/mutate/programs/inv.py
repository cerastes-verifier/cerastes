"""The inv variant alone, over the survivors whose file has a loop invariant."""
import concurrent.futures, json, shutil, tempfile
from pathlib import Path
import exec as ex
import load, run_contracts as rc

todo = [t for t in load.survivors() if rc.has_main(t[1].source)]
files = {}
for t in todo:
    files.setdefault(t[1].path, []).append(t)
pool = concurrent.futures.ThreadPoolExecutor(max_workers=4)
with (ex.RUN / "inv.jsonl").open("w") as out:
    for path, items in sorted(files.items()):
        s = items[0][1]
        inst, n = ex.instrument(s.source)
        if not n:
            continue
        rel = str(path.relative_to(load.TREE))
        d = Path(tempfile.mkdtemp(dir=ex.TMP))
        keep = [k for k in range(n) if ex.build(ex.instrument(s.source, {k})[0], "inv", 1, path.suffix, [], d)[0]]
        base = None
        if keep:
            b, _ = ex.build(ex.instrument(s.source, set(keep))[0], "inv", 1, path.suffix, [], d)
            if b:
                base = ex.execute(b, "inv", d)[0]
        out.write(json.dumps({"file": rel, "invariants": n, "kept": len(keep), "base": base}) + "\n")

        def one(t):
            m = t[2]
            text = ex.instrument(m.apply(s.source), set(keep))[0]
            dd = Path(tempfile.mkdtemp(dir=ex.TMP))
            b, why = ex.build(text, "inv", 1, path.suffix, [], dd)
            r = ("nobuild " + why[-150:], "") if b is None else ex.execute(b, "inv", dd)
            shutil.rmtree(dd, ignore_errors=True)
            return {"id": m.id, "place": t[3], "cls": r[0], "out": r[1][:600], "base": base}

        if base is not None:
            for r in pool.map(one, items):
                out.write(json.dumps(r) + "\n")
        out.flush()
        shutil.rmtree(d, ignore_errors=True)
print("END")
