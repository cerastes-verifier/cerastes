#!/usr/bin/env python3
# Lane F stage 1: the table of the three settings from the lane's out/ tree (copied to lane-f/out, without the .vpr).
import pathlib
import re
import sys

L = pathlib.Path(sys.argv[1])
SETTINGS = ["today", "eh2", "mj2"]
SETS = ["fa", "fa23", "c1", "c1c2", "c4", "cost"]


def load(setting, group):
    d = L / "out" / setting / group
    res = {}
    for f in sorted(d.glob("*.exit")):
        key = f.name[: -len(".exit")]
        if group == "c1c2" and key.startswith("c1_"):
            continue
        rc = int(f.read_text())
        secs = float((d / (key + ".secs")).read_text())
        text = (d / (key + ".out")).read_text() + (d / (key + ".err")).read_text()
        lines = [re.sub(r"(/work/cerastes|/tmp/)\S*/", "", l) for l in text.splitlines()]
        errs = sorted(set(l for l in lines if re.search(r"error:|cerastes: |internal|timeout|timed out", l)))
        res[key] = (rc, secs, errs)
    return res


def short(rc, errs):
    if rc in (124, 137):
        return "NOT MEASURED (killed)"
    if rc == 0:
        return "0 verified"
    cats = []
    for e in errs:
        m = re.match(r"([^:]+):(\d+):(?:\d+:)? error: ([a-z_-]+):", e)
        if m:
            cats.append(f"{m.group(3)}@{m.group(2)}")
        elif re.search(r"time(d)? ?out", e):
            cats.append("timeout")
        else:
            cats.append(re.sub(r"^.*?error: ", "", e)[:60])
    return f"{rc} " + " ".join(cats)


data = {(s, g): load(s, g) for s in SETTINGS for g in SETS}
rows = []
diffs = []
missing = []
for g in SETS:
    keys = sorted(set().union(*[data[(s, g)].keys() for s in SETTINGS]))
    for k in keys:
        cells = []
        sig = {}
        for s in SETTINGS:
            v = data[(s, g)].get(k)
            if v is None:
                cells.append("not run")
                missing.append((g, k, s))
                continue
            rc, secs, errs = v
            cells.append(f"{short(rc, errs)} ({secs:.0f} s)")
            sig[s] = (rc, tuple(errs))
        name, mode = k.rsplit(".", 1)
        rows.append(f"| {g} | {name} | {mode} | " + " | ".join(cells) + " |")
        if len(set(sig.values())) > 1:
            diffs.append((g, k, {s: data[(s, g)][k] for s in sig}))
out = ["# Lane F stage 1: Silicon flags (question 1707 (a)); limit 300 s", ""]
out += ["Cells: exit status, `category@line` of each error, wall time. `NOT MEASURED` is a kill by a limit.", ""]
out += ["| set | program | mode | today | --exhaleMode=2 | --moreJoins=2 |", "|---|---|---|---|---|---|"]
out += rows
out += ["", f"## Rows whose exit status or error lines differ between settings ({len(diffs)})", ""]
for g, k, v in diffs:
    out.append(f"### {g}/{k}")
    for s, (rc, secs, errs) in v.items():
        out.append(f"- {s}: exit {rc}, {secs:.0f} s")
        out += [f"    - `{e}`" for e in errs]
    out.append("")
out[2:2] = (L / "conclusion.md").read_text().splitlines()
(L / "stage1.md").write_text("\n".join(out) + "\n")
print(len(rows), "rows,", len(diffs), "differ,", len(missing), "missing")
