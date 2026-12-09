#!/usr/bin/env python3
"""Record 0073 item 15's rule over a whole regeneration (Part L, Commit 3 proof).

usage: check_item15.py BASE_DIR NEW_DIR                      (one pair, as before)
       check_item15.py --pair LABEL BASE_DIR NEW_DIR ...     (any number of pairs; each is judged by the rule alone)
       check_item15.py --retired SUBSTR ...                  (name a retired test: base-only files whose path holds SUBSTR are listed, not violations)
       check_item15.py --git LABEL REV PATH NEW_DIR ...      (the pair's base is PATH as committed at REV, taken by `git archive`
                                                             into a scratch directory; NEW_DIR is the working tree's)
The three trees of Commit 3's proof (every form may repeat in one call, exit 1 if any pair violates):
  --pair regeneration  build/m4.5f5/s2/bB/vpr       build/m4.5f5/s2/b3L/vpr
  --pair selftest      build/m4.5f5/s2/bB/selftest  build/m4.5f5/s2/b3L/selftest
  --git  lint-fixtures b84b0f66 scripts/testdata    scripts/testdata
(The self-test's directory holds the lowering cases' .vpr and .map; the lint fixtures' directory holds .c, .vpr, .vpr.map.)

For every kept file the two directories share (the tests that exist in both):
  * a .vpr is byte-identical;
  * a .map has the same number of lines, and each line is identical, or is a line whose LAST tab-separated field
    (the row's text) is the old call row's text and the new line's last field is the new call row's text built from
    the same four names (callee, noun, the pointer the list/tree is owned through, the allocation's pointer); every
    other field is identical.
  * no line of the new tree keeps the old text, and every old-text line of the base is changed (nothing is left
    behind, nothing else changes).
Files only in one tree are counted, not compared (new tests; the retired pins' files).  Exit 1 on any violation.
Item 15 (record 0073): old  "calls `f`, which needs the NOUN `x` owns, and folding one node back needs this function to
own the whole allocation `y` points to, without owning it"
new "calls `f` without owning the whole allocation `y` points to: `f` needs the NOUN `x` owns, and cerastes folds one
node back on demand".
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

OLD = re.compile(r"calls `([^`]+)`, which needs the (list|tree|nodes) `([^`]+)` owns, and folding one node back needs this function to own the whole allocation `([^`]+)` points to, without owning it")
# A line holds the OLD CALL ROW when its text is "calls `f`, which needs the ... folding one node back needs this function ...".
# The same fragment also ends 0071's old LOOP row ("this loop's invariant needs the list `n` owns when the loop begins, and
# folding one node back needs this function to own ..."), which item 15 does not touch: two stale lint probe maps
# (scripts/testdata/predicates/probes/audit_cl_r08, _r10) still hold it.  Such a line must stay identical (counted, noted).
OLD_CALL = re.compile(r"calls `[^`]+`, which needs the .*folding one node back needs this function to own")
OLD_LOOP = re.compile(r"this loop's invariant needs .*folding one node back needs this function to own")


def new_text(m):
    f, noun, x, y = m.groups()
    return f"calls `{f}` without owning the whole allocation `{y}` points to: `{f}` needs the {noun} `{x}` owns, and cerastes folds one node back on demand"


def walk(root):
    out = {}
    for d, _, files in os.walk(root):
        for n in files:
            if n.endswith(".pyc"):
                continue
            if n in (".regen.lock", "MANIFEST") and os.path.relpath(d, root) == ".":
                continue  # regen_vpr.py's own bookkeeping (a run id, the expected list), not a test's output
            p = os.path.join(d, n)
            out[os.path.relpath(p, root)] = p
    return out


RETIRED = []  # --retired SUBSTR: a base-only file whose path holds SUBSTR is a named retirement (listed, not a violation)


def check_pair(label, base, new):
    """Judge one pair of trees; returns the list of violations (printed under the label)."""
    b, n = walk(base), walk(new)
    both = sorted(set(b) & set(n))
    only_b = sorted(set(b) - set(n))
    only_n = sorted(set(n) - set(b))
    bad = []
    changed_lines = 0
    changed_files = 0
    base_old_lines = 0
    base_old_maps = sum(1 for r in b if r.endswith(".map") and OLD_CALL.search(open(b[r], encoding="utf-8", errors="replace").read()))
    loop_row_lines = 0
    for rel in both:
        with open(b[rel], "rb") as f:
            x = f.read()
        with open(n[rel], "rb") as f:
            y = f.read()
        if rel.endswith(".map"):
            xl = x.decode("utf-8", "replace").split("\n")
            yl = y.decode("utf-8", "replace").split("\n")
            if len(xl) != len(yl):
                bad.append(f"{rel}: {len(xl)} lines in base, {len(yl)} in new")
                continue
            file_changed = False
            for i, (p, q) in enumerate(zip(xl, yl), 1):
                if OLD_CALL.search(p):
                    base_old_lines += 1
                elif OLD_LOOP.search(p):
                    loop_row_lines += 1
                if p == q:
                    if OLD_CALL.search(q):
                        bad.append(f"{rel}:{i}: the old call row text is still there")
                    continue
                pf, qf = p.split("\t"), q.split("\t")
                m = OLD.fullmatch(pf[-1])
                if len(pf) != len(qf) or pf[:-1] != qf[:-1] or m is None or new_text(m) != qf[-1]:
                    bad.append(f"{rel}:{i}: a change that is not item 15's rule:\n  - {p}\n  + {q}")
                    continue
                changed_lines += 1
                file_changed = True
            changed_files += 1 if file_changed else 0
            if any(OLD_CALL.search(line) for line in yl):
                bad.append(f"{rel}: old call row text remains in the new map")
        elif x != y:
            bad.append(f"{rel}: differs (a .vpr or other file must be identical)")
    print(f"[{label}] compared {len(both)} files in both; {changed_files} maps changed by the rule (of {base_old_maps} base maps "
          f"holding the old text), {changed_lines} lines; {base_old_lines} base lines held the old text; "
          f"{len(only_n)} only in new, {len(only_b)} only in base")
    for r in only_b:
        if any(sub in r for sub in RETIRED):
            print(f"[{label}] only in base (named retirement):", r)
        else:
            print(f"[{label}] only in base:", r)
            bad.append(f"{r}: only in base (a retired file must be named with --retired; the rule does not cover it)")
    new_old = 0
    for r in only_n:
        # a test that is new in this regeneration is written with the new text from the start
        if r.endswith(".map"):
            with open(n[r], "rb") as f:
                if OLD_CALL.search(f.read().decode("utf-8", "replace")):
                    bad.append(f"{r}: a new file's map holds the old call row text")
                    new_old += 1
    if changed_lines != base_old_lines:
        bad.append(f"{base_old_lines} old-text lines in the base but {changed_lines} lines changed by the rule")
    if loop_row_lines:
        print(f"[{label}] NOTE: {loop_row_lines} base lines hold the old LOOP row's text (not item 15's): they must stay identical, and do")
    if base_old_lines == 0:
        print(f"[{label}] NOTE: the base holds no old call row text; the rule was checked vacuously")
    for line in bad[:40]:
        print(f"[{label}] VIOLATION", line)
    if len(bad) > 40:
        print(f"[{label}] ... and {len(bad) - 40} more")
    print(f"[{label}]", "RULE HOLDS" if not bad else f"{len(bad)} VIOLATIONS")
    return bad


def git_base(rev, path, scratch):
    out = os.path.join(scratch, "base")
    os.makedirs(out)
    arch = subprocess.run(["git", "archive", rev, "--", path], check=True, stdout=subprocess.PIPE).stdout
    subprocess.run(["tar", "-x", "-C", out], check=True, input=arch)
    return os.path.join(out, path)


def main():
    args = sys.argv[1:]
    pairs = []
    scratch = None
    try:
        if len(args) == 2 and not args[0].startswith("--"):
            pairs.append(("trees", args[0], args[1]))
        else:
            while args:
                if args[0] == "--retired" and len(args) >= 2:
                    RETIRED.append(args[1])
                    args = args[2:]
                elif args[0] == "--pair" and len(args) >= 4:
                    pairs.append((args[1], args[2], args[3]))
                    args = args[4:]
                elif args[0] == "--git" and len(args) >= 5:
                    if scratch is None:
                        scratch = tempfile.mkdtemp(prefix="check_item15_")
                    pairs.append((args[1], git_base(args[2], args[3], tempfile.mkdtemp(dir=scratch)), args[4]))
                    args = args[5:]
                else:
                    print(__doc__)
                    return 2
        if not pairs:
            print(__doc__)
            return 2
        total = 0
        for label, base, new in pairs:
            total += len(check_pair(label, base, new))
        print("ALL RULES HOLD" if total == 0 and len(pairs) > 1 else (f"{total} VIOLATIONS in all" if total else ""))
        return 1 if total else 0
    finally:
        if scratch:
            shutil.rmtree(scratch, ignore_errors=True)


sys.exit(main())
