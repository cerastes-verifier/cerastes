# Audit L (M4.5f3 session 4): Part L, lemmas (record 0074 items 16 to 18): one full round, 90 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s4/audit-l/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-2.md` (as well as handing it back). **At most 4 verifier runs at a
time** (another agent runs the Part L tests beside you). Stop every process you start. Time box: 90 minutes; lead
with the verdict.

**What Part L is.** A lemma: `CERASTES_LEMMA(void f(params) contract { body })` at file scope, a spec-only function
(the EDG fork's `cerastes::ghost` attribute) that another compiler never sees; a lemma call `CERASTES_GHOST(f(args));`
directly in a block of a function's body or in a lemma body. cerastes verifies the lemma as a Viper method with its
body and makes the call a method call (the lemma's `requires` checked at the call, its `ensures` given to the caller).
The program another compiler builds is the program without every ghost attribute. **Record 0074** items 13 to 18
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`): item 16 (with "Settled before Part L's code (session 4)"
(a) to (g)), item 17, and item 18's argument (i) to (iv) for why erasing ghost code is sound — they are the rule.

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
detached at the snapshot `refs/tmp/f3-s4-snap-l1`, its `build/` holding the frozen binaries
`build/m4.5f3/s4/frozen/l1/` (sha256 in its `SHA256` file); `. build/env.sh` there; `third_party/*`, `build/edg` and
`build/tools` are symlinks to the session worktree's):
- `git diff 3e70c9cc refs/tmp/f3-s4-snap-l1 -- src include` (Part L whole: `src/backend/encode.cpp`,
  `annotation_checks.cpp`, `src/vir/{vir.h,vir.cpp,check.cpp,lower.cpp}`, `src/viper/selftest_cases64.inc`);
- the design notes and reports, in `build/m4.5f3/s4/`: `il-analyst/l-vir-form.md` (the VIR), **`il-analyst-l2-report-1.md`
  (the table of `instance_call_rules`' clauses and why a lemma call keeps each or not: attack it)**,
  `il-analyst-l2-report-2.md`, `edg-backend-l/l-reader.md` (the IL and the reader), **`edg-backend-l2-report-1.md` (the
  table of every `is_spec_routine` call site: a lemma is NOT a specification function there, a plan deviation; attack
  it)**, `edg-backend-l3-report-1.md` and `-2.md` (the front-end half, the encoder fixes, the proofs);
- the test drafts `build/m4.5f3/s4/test-mutator-l/drafts/` (141 files, being corrected now; file list
  `build/m4.5f3/s4/test-mutator-l/filelist.md`): use them as starting points, not as evidence;
- `internal/pending/m4.5f3/planning/backend.md` §7 (traps A1, A2, S1 to S3, E1 to E4).

**The attacks** (each with a program; `build/cerastes verify` in the audit worktree; the native compilers, gcc and clang
with `-U__CERASTES__`, to show what the erased program does; a wrong verdict is a program that verifies while its
erased build can break its contract):
1. **Item 18 (iii), termination:** `false` proved by non-termination (a lemma that calls itself with no measure, with a
   measure that does not descend, through a call of an earlier lemma that calls back by any route); a lemma with no body
   (a declaration only, a definition in another file, from a header, a system header); a lemma whose method prints
   `decreases _`; a lemma that contains a loop, `goto`, `switch`, a statement expression, a `_Noreturn` call.
2. **Item 18 (ii), no effects:** memory or a real local changed through a lemma: a write through a parameter, an alias,
   a pointer local, an `unfold`/`fold` that changes what the caller's state means, a `free` or allocation, a call of a
   real function from a lemma body; a lemma call whose erasure changes a run (it reads `errno`, a `volatile`, or its
   argument evaluation has an effect: `lem(x++)`, a call in an argument).
3. **Item 18 (iv), forging or dropping:** a lemma that `ensures` an instance it does not hold, drops one without a leak
   row, duplicates one; a lemma call whose argument reads through the instance the lemma consumes
   (`lem(n, node_values(n))` with `requires nodes(n)`): is the passed value the pre-call value, can the caller then
   assume the post-call instance has it; a lemma over a cerastes-written list predicate (`cerastes_owns_block`).
4. **Item 18 (i) and item 16 (a), names:** a lemma named anywhere but as the callee of an accepted lemma call — in a
   `requires`, an `ensures`, a loop invariant, a `decreases`, a `check`, a ghost initializer or assignment, a lemma's
   own contract, a sub-expression of a lemma body (`if ((lem(1), c))`), `&lem`, `sizeof(lem(1))`, `_Generic`, a
   template argument, an `extern "C"` block, a C23 implicit declaration (a call before the definition), a namespace
   variable of the same name; the `is_spec_routine` table's eight sites.
5. **Traps A1, A2:** an attribute on a lemma or its parameter that no reader asks for (`[[gnu::...]]`, a cerastes
   marker), a lemma treated as an ordinary function anywhere (verified as code, callable from code).
6. **Positions and rows:** each row of a lemma call at the ghost statement's line; a `check` inside a lemma at its
   own line; the leak rows at a lemma's end.
Classify each finding blocking (a wrong verification) / should-fix / note; mark each claim [R] (seen in output you
produced or code you read) or [I] (inferred); give each finding a program.
