#!/usr/bin/env python3
"""Smoke sweep of record 0081 item 1: one probe a file, after every least statement the binary emitted.

  probe.py gen OUTDIR LIST          LIST: lines `<key> <vpr>`; writes OUTDIR/<key>.p<k>.vpr and OUTDIR/jobs.txt
  probe.py check OUTDIR             reads the Silicon outputs; prints each probe that is not reported

The probe is `assert !(C > 0)` directly after the statement's `inhale`; `assert !(g && C > 0)` where the marked row of the same
receiver and field stands in an `if (g) {` that opens after the statement (a guarded atom)."""
import re
import sys
from pathlib import Path

STMT = re.compile(r"^(\s*)inhale \((.+?) > 0\) ==> \(\(forall .*?\((lm__\d+) <= perm\((.*?)\)\)\) && .*// cerastes:inhale-ok ")


def statements(lines):
    """[(line index, indent, count, place)] of the least statements; any other `inhale`/`assume` line is an error"""
    out = []
    for i, line in enumerate(lines):
        code = line.split("//")[0]
        if re.search(r"\b(inhale|assume)\b", code):
            m = STMT.match(line)
            if not m:
                sys.exit("unparsed inhale/assume line %d: %s" % (i + 1, line[:200]))
            out.append((i, m.group(1), m.group(2), m.group(4)))
    return out


def guard(lines, stmt, place):
    """the condition of the `if` around the statement's marked row that opens after the statement, else None; also the row's line"""
    for i in range(stmt + 1, len(lines)):
        line = lines[i]
        if re.match(r"(method|function|predicate) ", line):
            break
        s = line.strip()
        if s.startswith("assert forall ") and (" ==> acc(%s, " % place in s or " ==> acc(%s)" % place in s):
            ind = len(line) - len(line.lstrip())
            for j in range(i - 1, stmt, -1):
                l2 = lines[j]
                i2 = len(l2) - len(l2.lstrip())
                if l2.strip() and i2 < ind:
                    m = re.match(r"\s*if \((.*)\) \{$", l2)
                    return (m.group(1) if m else None), i
            return None, i
    return None, None


def gen(outdir, listfile):
    out = Path(outdir)
    out.mkdir(parents=True, exist_ok=True)
    jobs, norow = [], []
    for entry in open(listfile).read().split("\n"):
        if not entry.strip():
            continue
        key, vpr = entry.split()
        lines = open(vpr).read().split("\n")
        for k, (i, ind, count, place) in enumerate(statements(lines)):
            g, row = guard(lines, i, place)
            if row is None:
                norow.append("%s statement %d line %d: no marked row for %s" % (key, k, i + 1, place))
            cond = "%s > 0" % count if g is None else "(%s) && (%s > 0)" % (g, count)
            new = lines[: i + 1] + ["%sassert !(%s) // smoke probe" % (ind, cond)] + lines[i + 1 :]
            dst = out / ("%s.p%d.vpr" % (key, k))
            dst.write_text("\n".join(new))
            jobs.append("%s %d" % (dst, i + 2))
    (out / "jobs.txt").write_text("".join(j + "\n" for j in jobs))
    print("%d probe(s), %d without a marked row" % (len(jobs), len(norow)))
    for n in norow:
        print(n)


def check(outdir):
    out = Path(outdir)
    total = reported = 0
    for entry in (out / "jobs.txt").read_text().split("\n"):
        if not entry.strip():
            continue
        vpr, line = entry.rsplit(" ", 1)
        total += 1
        log = Path(vpr + ".out")
        text = log.read_text() if log.exists() else ""
        hit = re.search(r"Assert might fail\. Assertion !.*@%s\.\d+--" % line, text)
        finished = re.search(r"Silicon (finished verification successfully|found \d+ error)", text)
        if hit and finished:
            reported += 1
        else:
            why = "no output" if not text else ("Silicon did not finish" if not finished else "NOT REPORTED")
            print("%s line %s: %s" % (vpr, line, why))
    print("%d of %d probes reported" % (reported, total))


if __name__ == "__main__":
    if sys.argv[1] == "gen":
        gen(sys.argv[2], sys.argv[3])
    else:
        check(sys.argv[2])
