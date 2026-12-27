# Audit DL: the lint of order D (record 0081 item 4 and item 7 (4)), 2026-12-26, 22:22 to 22:34 New York time

Tree: AW = S/d2-wt; its four script files are byte-identical to W's working tree. Oracle: S/c1-wt/scripts/lint_viper.py (equals snapshot c1). Scratch: S/auditor-dl/ (diff.py, whole.py, more.py, cells.py, classify.py, lint_cand.py, p/, emit/).

## Verdict

- **Nothing blocks for soundness. One finding (F1) should be fixed in Commit 2:** the new reading does accept some calls whose marked row Commit 1's lint refused for a wrong offset or a wrong count, not for its order.
- Why F1 is not blocking: the rows are `assert`s and the call itself takes the callee's precondition, so a wrong row cannot make a wrong program verify. What is lost is the lint's sight of an encoder bug. This is by reading; I ran no prover.
- A call over cells is read as before (629 of 629 mutants answered with the same list), plus the new refusal of an owned row in front.
- I found no wrong classification (cell against leaf): 466 judged ranges, 0 disagreements with a second reading of the header.

## Findings

**F1. SHOULD FIX (with Commit 2). A marked row in front of the shape row is not read at all when it stands outside the run and its bounds are wrong, or it has an amount.** AW/scripts/lint_viper.py 15623 to 15642 and 15661.
- Cause: (U) and (R) read from `start`, the top of the contiguous run. A row above the run is refused only through `mine`, which wants exactly `(A, offset_of(A)+T, ..+N)` and no amount. So a row that is itself wrong escapes both. Commit 1 read every row between the shape row and the call.
- Measured: each mutant of the front rows against its twin (the same lines behind the shape row, Commit 1's lint), 33 texts, 180 rows a class. `lint_offset_calls` has the gap in 15 classes, always for a run's first row or a row above an interposed line. The whole lint (map shifted, no token check; two texts a class) still accepts 8 of the 15:

| Front row | Commit 1 on the twin | New lint, whole |
|---|---|---|
| lower bound `offset_of(A) <= k`, then `t := 5` or a label | refused | CLEAN |
| another count, then `t := 5` or a label | refused | CLEAN |
| offset 0 for T in the whole row, then `t := 5` or a label | refused | CLEAN |
| first row with the amount `1/2` and no offset in the lower bound | refused | CLEAN |
| first row with the amount `1/2` and another count | refused | CLEAN |

- The other 7 classes (a guard, an extra antecedent, `&& true`, an interposed `assert`) are refused by other rules: the `forall` shapes or the missing map entry.
- Example, clean today, in place of the first front row of `e2c3b2_struct_lost_above_ok.vpr`:
  `assert forall k: Int :: { loc(member(loc(block_of(t__0), k), 0), 0) } ((offset_of(t__0) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> acc(loc(member(loc(block_of(t__0), k), 0), 0).v_int, 1/2)`
- Repair I tried (S/auditor-dl/lint_cand.py): behind the `if not leading: .. else: ..` block, for `w in range(before + 1, start)`, refuse any line that names `block_of(A)` or `offset_of(A)`. The base is a fresh temporary, so nothing about it belongs there. Result: 0 new refusals on 375 emitted files (the 366 of d2/st and d2/vpr with a range at an offset, and my 9 probes), and all gap mutants of the 15 classes refused. It also covers cells. It needs its own tests, one with an amount and one with an interposed line.
- lint_battery.py misses this because its rows change one thing at a time.

**F2. NOTE, older than Part D. The count may be assigned between the shape row and the call when the call passes the count's own local.** 15643 to 15646 (`if local == want: continue`). `two_calls.vpr` with `t__1 := 77` behind line 119 or 156, or `t__6 := 77` behind line 157: CLEAN in both lints. Between the first marked row and the shape row the new lint refuses it (the run breaks), which Commit 1 did not. The docstring's "A, T and N are assigned before it" holds only up to the shape row. Cheap to close beside the base's test (`q <= w < n`).

**F3. NOTE, older. The base of a range of cells may be assigned between the shape row and the call:** CLEAN in both lints (`e2c3b2_call_owns_ok.vpr`, `t__6 := null`). For structures the new lint now refuses this, an improvement.

**F4. NOTE, older, fail closed. Two correct shapes are refused by both lints alike:**
- a guarded range at an offset (`guarded.c`, already in the lint-owner's report);
- one call that takes an owned range or element of `int` at an offset and one of a structure with an array member: the separation row is refused for a bare `offset_of(t__3)` (p/elem_two.c, p/mixed.c).
No corpus file has them. A row for `m8.md` or the next lint session.

## The questions of the briefing

- **Same text:** the new lint refuses at least what Commit 1's does. No `add` was removed and the window only grew (by reading). F1 is about the moved text.
- **Base, offset, count assigned between the first marked row and the call:** base refused everywhere; offset refused in every text I had (none passes the offset's own local, which the skip of F2 would let through too). Count: F2.
- **A marked row of another range or count:** refused inside the run (0 gaps for another count, a literal count, another or no offset, a narrowed bound, another base in the bounds); outside it, F1. A row of another base ends the run: no gap against Commit 1.
- **Dropped, doubled, guarded row:** a dropped or doubled row is accepted by both lints (the docstring says rows are not counted). A row under `if (g) { }`, or `if (false) { }`, is accepted by both (guards are not read). A guarded `assert` is refused by the `forall` shapes.
- **Two calls in one expression, nested and conditional calls, calls in a loop condition, two structure ranges and two cell ranges in one call, a marked (uninit) parameter, local and global arrays:** I emitted these with the frozen d2 (p/). The new lint has 0 problems on five of the probes (cells_two, struct_two, adjacent, globals, uninit), and refuses c1's old order in each that has a structure range.
- **Element atoms:** rows with an inner binder are classified and read right (`element.vpr`, and elem_two apart from F4).
- **Rows and matrices at an offset:** the front end refuses the row pointer form (reproduced with `rows.c`), so no text exists to judge.
- **Classification against the emitter:** `owned_first` (lower.cpp 20314) also excludes whole global arrays and array parts. Neither reaches this rule: the base of the first is no formal, the second has no offset (by reading).

## Claims of lint-owner-report-4 reproduced

- `OrderDCallTests` 10 OK; `OrderDClassTests` and `CallClassTests` 8 OK. Weakenings 2, 13, 14, 15 and 17: killed.
- `ranges.vpr` and `two_calls.vpr` equal the emitted self-test texts; W's replaced `part_c` fixture equals the emitted one.
- `lint_offset_calls` of the new lint over the 366 emitted files: 0 problems.

## Not checked

- The token-level check on my mutants; Silicon on any of them.
- The whole test files, the 109-file battery, the other 13 weakenings, and the whole lint over 5,555 self-test files: the lint-owner's logs only.
- The order at offset zero, which record item 7 (4) says the lint does not read.
- `p/onlyarr.c` (a structure whose only member is an array): both lints give the same 26 `forall` refusals, so it says nothing about this rule beyond a right classification. I did not look into those refusals.
- c++20 emissions of my probes.

No prover ran: 30 `cerastes verify` calls that kept the text or were refused by the front end, all through memrun with the simulated timeout. Nothing of mine is running. I wrote only under S/auditor-dl/ and this file.
