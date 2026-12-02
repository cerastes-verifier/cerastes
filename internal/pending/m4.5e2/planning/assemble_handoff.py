#!/usr/bin/env python3
"""Assemble the consolidated internal/handoff.md from: the head (handoff-head.md), the regrouped section 3
(handoff-s3.md), sections 4 to 7 of the old file with the edits below, the section 8 digest (handoff-s8.md)
and this planning's questions (handoff-s8-tail.md).  The old file is read from git (commit 9b785a0a)."""
import subprocess
import sys
from pathlib import Path

SCRATCH = Path(__file__).resolve().parent
REPO = Path("/Users/mattborland/Documents/cerastes/cerastes")
OLD_REV = "9b785a0a"


def one(text, old, new):
    n = text.count(old)
    if n != 1:
        sys.exit(f"anchor found {n} times, expected 1: {old[:70]!r}")
    return text.replace(old, new)


def cut(text, start_marker, end_marker, new):
    """Replace from start_marker (inclusive) up to end_marker (exclusive)."""
    a = text.find(start_marker)
    b = text.find(end_marker)
    if a < 0 or b < 0 or b <= a or text.count(start_marker) != 1 or text.count(end_marker) != 1:
        sys.exit(f"cut markers not found once in order: {start_marker[:50]!r} .. {end_marker[:50]!r}")
    return text[:a] + new + text[b:]


old = subprocess.run(["git", "-C", str(REPO), "show", f"{OLD_REV}:internal/handoff.md"], check=True,
                     capture_output=True, text=True).stdout
i4 = old.index("\n## 4. Session plans\n") + 1
i8 = old.index("\n## 8. Questions for the owner\n") + 1
mid = old[i4:i8]

mid = one(mid, "(0064 is M4.5e1e2's; 0065 is the\n  next).",
          "(0064 is M4.5e1e2's; 0065 is M4.5e2's,\n  filed by its first session from its plan's section 7; 0066 is the next).")
mid = one(mid, "**Part W added** (by default,\n  until the owner answers questions 438 to 442 in §8):",
          "**Part W added** (the owner confirmed\n  them on 2026-12-02, \"Follow recommendation\" for each of questions 438 to 442; §8):")

# 4.2: the table of M4.5e1's finished sub-sessions becomes a pointer; e1f keeps its line
mid = cut(mid, "**M4.5e1 Arrays** (planned 2026-11-11;", "**Since the re-plan of 2026-12-01** M4.5e1e2 had one session left",
          "**M4.5e1 Arrays** (planned 2026-11-11; `.claude/plans/m4-5e1-arrays.md`; questions 226–228) is done but for e1f:\n"
          "records 0059 to 0064, a row per sub-session in `plan.md`'s Done table, their plans in `.claude/plans/`; the table\n"
          "of its seven sub-sessions as it stood is `git show 9b785a0a:internal/handoff.md` §4.2. **M4.5e1f** (range call\n"
          "rows: the minimum read amount over a range, question 238, and `owns_range`'s row order D, question 242) was\n"
          "planned after e1c from its spike S45 (r) (`.claude/plans/m4-5e1-arrays.md` section 10; §3 \"M4.5e1f\") and runs\n"
          "at any time.\n\n")
mid = one(mid, "order of the sessions below is `plan.md`'s \"The order of what is left\": M4.5e2, then f1 to f3, then (in §4.3)",
          "order of the sessions below is `plan.md`'s \"The order of what is left\": M4.5e2 (planned 2026-12-02), then f1 to f3, then (in §4.3)")

# 4.2: M4.5e2's brief becomes a pointer to its plan
mid = cut(mid, "**M4.5e2 Pointer arithmetic and heap arrays** (needs e1a, e1b and d2a, all done;",
          "**M4.5f1 Predicates and pure functions.**",
          "**M4.5e2 Pointer arithmetic and heap arrays** (planned 2026-12-02; **its first execution session is next**).\n"
          "Everything is in its plan, `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`: the scope by part with\n"
          "what needs each part, the survey facts and the traps (section 5), record 0065's rule text with the tables of\n"
          "probe P86 and spikes S51 to S54 (section 7), the parts with their owners, proofs and audit rounds (section 8),\n"
          "the Flips (section 11) and each agent's briefing (section 14). It is one plan for every session of the row (five\n"
          "expected; the owner, question 446); a later session is started with `M4.5e2, session <k>, from Part <X> (…)`,\n"
          "runs the plan's Step 0 on its own base and re-surveys any part planned more than a session ago. What the plan\n"
          "leaves to other sessions is in `plan.md`'s rows of M4.6 and M4.8 and in M8's entry \"From M4.5e2's plan\". The port\n"
          "sources of the later sessions are `internal/pending/m4-replan/d-port-sources.md` (`~/Documents/verifast`).\n\n")

# 4.3: what M4.5e2's plan leaves M4.6 and M4.8
mid = one(mid, "address-taken `const` local (M4.5b2a's pins `reject_address_of_const_global.c`, `reject_case_const_address_taken.cpp`)\ncome with it.",
          "address-taken `const` local (M4.5b2a's pins `reject_address_of_const_global.c`, `reject_case_const_address_taken.cpp`)\n"
          "come with it. **From M4.5e2's plan:** a `char` buffer on the heap (`malloc(n)`, `calloc(n, 1)` for a character type)\n"
          "stays rejected there and is M4.6's.")
mid = one(mid, "(unions, floating point, `volatile`/`_Atomic`/`_BitInt`/vector types, variadic functions and `printf`, several\ntranslation units, concurrency).",
          "(unions, floating point, `volatile`/`_Atomic`/`_BitInt`/vector types, variadic functions and `printf`, several\n"
          "translation units, concurrency). **From M4.5e2's plan** (record 0065 item 1; the owner, question 466): two range\n"
          "atoms, or a range atom and a cell atom, on one parameter (so `owns(a[i]) && owns(a[j])`; record 0060 item 1); heap\n"
          "arrays of structures with an array, `owning` or marked member; arrays of owning pointers; a range atom written in a\n"
          "loop invariant if that plan's spike S52 (c) leaves it rejected.")

# 6: the tutorial line
mid = one(mid, "M4.5e2 with pointer arithmetic (and the in-place loop of cut 1, §3)",
          "M4.5e2 with pointer arithmetic (and the in-place loop of cut 1: its plan's section 15)")

head = (SCRATCH / "handoff-head.md").read_text(encoding="utf-8")
s3 = (SCRATCH / "handoff-s3.md").read_text(encoding="utf-8")
s8 = (SCRATCH / "handoff-s8.md").read_text(encoding="utf-8")
tail = (SCRATCH / "handoff-s8-tail.md").read_text(encoding="utf-8")
for name, part, start in (("head", head, "# Handoff after the planning of M4.5e2"),
                          ("s3", s3, "## 3. Open notes, by the session that consumes them"),
                          ("s8", s8, "## 8. Questions for the owner"),
                          ("tail", tail, "### The planning of M4.5e2 (2026-12-02)")):
    if not part.startswith(start):
        sys.exit(f"{name} does not start with {start!r}")

out = head.rstrip("\n") + "\n\n" + s3.rstrip("\n") + "\n\n" + mid.rstrip("\n") + "\n\n" + s8.rstrip("\n") + "\n\n" + tail.rstrip("\n") + "\n"
target = REPO / "internal" / "handoff.md"
if "--dry-run" in sys.argv:
    print(len(out.split("\n")), "lines (dry run)")
else:
    target.write_text(out, encoding="utf-8")
    print(len(out.split("\n")), "lines written to", target)
