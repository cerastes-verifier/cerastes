#!/usr/bin/env python3
"""classify.py <step>...: for every differing key of S/step0/diff-<step>.txt: exit status and diagnostics (severity, tag,
line, file) at base and tip, what only one side has, and else the first differing text line.  Writes detail-<step>.tsv:
kind <tab> key <tab> base exit <tab> tip exit <tab> only-base <tab> only-tip <tab> note.
kind: exit (the status differs), diag (the set of (severity, tag, line) differs), text (else)."""
import collections
import difflib
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/scripts")))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cmp0  # noqa: E402
import run_tests as rt  # noqa: E402

S = cmp0.S
DIAG = re.compile(r'^"(?P<file>[^"]+)", line (?P<line>\d+)(?: \(col\. \d+\))?: (?P<sev>[a-z ]+?) ?(?:#(?P<tag>[A-Za-z0-9_-]+))?(?:-D)?:',
                  re.M)
NOFILE = re.compile(r"^(?:cerastes: )?(?P<sev>error|warning)[: ](?P<msg>.*)$", re.M)


def diags(text):
    out = collections.Counter()
    for m in DIAG.finditer(text):
        out[(m["sev"].strip(), m["tag"] or "-", int(m["line"]), Path(m["file"]).name)] += 1
    for m in NOFILE.finditer(text):
        out[(m["sev"], m["msg"][:100], 0, "-")] += 1
    return out


def exit_of(text):
    m = re.search(r"^# exit (\S+)$", text, re.M)
    return m.group(1) if m else "-"


def show(c):
    return "; ".join(f"{s} {t} @ {f}:L{n}" + (f" x{k}" if k > 1 else "") for (s, t, n, f), k in sorted(c.items(), key=str))


def one(step):
    a, b = S / "step0/base" / step, S / "step0/tip" / step
    rows = []
    for line in (S / f"step0/diff-{step}.txt").read_text().splitlines():
        kind, key = line.split(" ", 1)
        if kind != "differ":
            rows.append((kind, key, "", "", "", "", ""))
            continue
        x, y = (cmp0.norm((d / key).read_bytes()).decode("utf-8", "replace") for d in (a, b))
        ex, ey = exit_of(x), exit_of(y)
        dx, dy = diags(x), diags(y)
        ob, ot = dx - dy, dy - dx
        note = ""
        if ex != ey:
            k = "exit"
        elif ob or ot:
            k = "diag"
        else:
            k = "text"
        if not ob and not ot:
            d = [ln for ln in difflib.unified_diff(x.splitlines(), y.splitlines(), lineterm="", n=0)
                 if ln[:1] in "+-" and not ln.startswith(("---", "+++")) and not ln[1:].startswith("# ")]
            note = " || ".join(d[:4])[:400]
        rows.append((k, key, ex, ey, show(ob), show(ot), note))
    (S / f"step0/detail-{step}.tsv").write_text("".join("\t".join(r) + "\n" for r in rows))
    print(step, dict(collections.Counter(r[0] for r in rows)))


if __name__ == "__main__":
    for s in sys.argv[1:]:
        one(s)
