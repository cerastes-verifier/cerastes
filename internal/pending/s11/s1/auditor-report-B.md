# Audit B (S11 session 1): Part B, the null test on the other root (record 0065 item 19b)

Auditor (fresh instance), 2026-12-22 00:41Z to 01:20Z. Snapshot `ca249124` read in `S/audit-b-wt` (diff against `aa555bda`);
binaries `S/frozen/b1` (checksums OK; the snapshot's `src/` files equal `SRC.SHA256SUMS`, 6 of 6) and `S/frozen/a1` for
"before". S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`. Probes `S/audit-b/p/` (14 files),
outputs and Viper `S/audit-b/out/`, the table of all 88 verifier runs `S/audit-b/runs.txt` (20 exit 0, 65 exit 1, 3 exit 2
for a literal array count my first `w7.c` used; **no exit 3, no timeout**). One verifier run at a time, each under `timeout`
and `setsid --wait`; nothing of mine is running. [R] = read in code or in output I produced; [I] = inferred.

## Verdict: passed with should-fix. Blocking list: empty.

- **No wrong program verified.** 54 wrong functions in 10 probe files, all reported (C23), beside 24 correct twins in the same
  files that verify; 8 false checks on four shapes all reported; the same in C++20 for the files listed below [R].
- **No correct program that verifies on a1 fails on b1** in my probes (24 correct functions verify on b1; the two that fail
  on b1 fail the same way on a1) [R].
- **S1 is needed before the commit:** the snapshot's own lint refuses Part B's back-edge leak rows (fail closed).

## Why a wrong program cannot verify through this diff

1. **The premise holds at the four sites** [R, `S/audit-b-wt/src/vir/lower.cpp`]. A token guard is built in two places only
   (`grep '\.gt = '`): `add_token` 26229 (`rootref != null`, and `add_place` sets `lroot = rootref`, 26186) and the heap
   place 26599 (`gnull` = `hb != null`, `lroot = hb`, 26528). A heap array place is built in three (`grep 'ha.guard = '`):
   26311 and 26671 (`gnull` of the same `hb` the test names) and 26645 (`tp.gt && tk`). So at 26235 and 26610 the tested
   `o.lroot` is the root whose token guard begins with that test; at 28271 and 28286 the tested `hb` is the root the part's
   guard begins with, and the part's `bound` is taken from that same `hb` (26288/26304, 26506/26664; nested members too).
   Roots the loop assigns are read through the entry ghost (`hb_`, 26470; `eb_`, the method-entry load), never the moving
   variable.
2. **The premise is not what soundness rests on.** `lower.cpp` emits no `inhale`/`assume` (`grep`: comments only); none in
   the 83 Viper files my runs kept [R]. Every reader of the three widened guards has them as the guard of an invariant or
   the antecedent of a checked row (28979, 28981, 29774, 31581; 32639 is `!(gj && gt && same block)`, which a wider `gt`
   makes harder) [R: every `.gt` reader; no `not_(…gv/guard/gt)` otherwise]. An invariant is exhaled at the entry and at
   the back edge at the snapshot amount (`kt := perm(..)`), so two places on one slot ask for twice what is held: a false
   premise fails the entry check, it cannot verify [I, the record's argument; every probe agrees].
3. **The one line that gets easier is the leak row's exemption** (`loop_token_exemption`, 31187-31196, reads `pl.gt`).
   Checked mechanically (`S/audit-b/exempt_check.py`): every `kt` term of every `forperm` row has in its method a token
   invariant with the **identical guard, pointer and `kt_`**: 94 of 94 terms in the 96 changed files of the regeneration,
   190 of 190 in the 65 files `frozen/b1` emitted for my probes and the 21 new tests [R]. So an exempted token is one the invariant carries on.
4. **What changed in the emitted Viper** [R, a script over `S/a1/{vpr,st}` against `S/il-analyst-b/{vpr,st}`]: 594 lines,
   365 `invariant`, 151 rows `if (!(G ==> ..))`, 40 `assert G ==> ..`, 34 `assert forperm`, 4 empty splits; no assignment
   (so no `wblock_on` temporary moved), no wrapped conjunct under a negation outside a row.

## Probes (all on `frozen/b1`; "reported" = at least one error inside the function, listed per line in `out/*.log`)

| File | What | Wrong functions reported | Correct controls |
|---|---|---|---|
| `w1.c` | token sites, locals/parameter: free, hand-on (`take`), drop in the iteration; O assigned in the loop to A's block and to a new block; `break`, `return`, `continue`; one block two non-null roots; null on one path; two nulls; `main`'s end | 12 of 12 | (the suite's) |
| `w2.c` / `c2.c` | site 4a, no int array in the unit: `x = &s->a[1]`; x into s's part or its own block; two structures; a nested structure's part; x null at entry and assigned in the loop to a part; s freed in the loop; use after free | 7 of 7 | 5 of 5 verify (`w2b`'s twin **fails on a1 at L52, verifies on b1**) |
| `w3.c` / `c3.c` | the same in a unit that allocates an int array (`tk_h` ghosts present) | 7 of 7 | 5 of 5 |
| `w4.c` | site 3, parts: two roots one block; t null then `t = s` in the loop; two structure types; parameters | 5 of 5 | 3 of 3 |
| `w5.c` | site 1, loaded roots (`h->x`, `*pp`): free in the loop, hand-on, double free, never freed | 5 of 5 | 2 of 2 |
| `w6.c` | global pointers (`eb_`/`lb_`): free in the loop, `g1 = g2` then both handed back, dropped | 3 of 3 | 1 of 1 |
| `w7.c`, `w9.c` | where A and B meet (int array in the unit): 19a's cell place (`r = &s->b`, s unused by the loop) and a range place beside a null root's part; a loaded root null at function entry set to the other root's block | 7 of 7 | 5 of 5 |
| `w8.c` | vlibc's allocator (`ktv_`): drop per iteration, wrong `free`, free in the loop, never freed, swapped allocator | 5 of 5 | 1 of 1 |
| `w11.c` | an owning local beside a plain local and a null root: handoff then double free, owner overwritten, alias freed twice | 3 of 3 | 2 of 2 |
| `v1.c` | vacuity: false `check` in the body and after the loop, four shapes (local beside null parameter; cell beside null part, local and parameter; loaded roots) | 8 of 8 checks | |

C++20: `w1 w2 c2 w4 w5 w6 w7 w9 v1` give the same outcomes [R]. `w1` on a1: every error b1 reports, plus nine `permission`
errors at the call beside the null root (26, 49, 72, 99, 118, 145, 171, 199, 296): Part B removes exactly those [R].
`w10.c` (a global null at function entry, given a block before the loop) is uninformative: its correct control fails too.

## Claims reproduced / not

- [R] `nulltest_pairs.py --dirs S/a1/vpr S/il-analyst-b/vpr`: 96 files, 0 failing, 527 lines, 749 conjuncts; the changed
  set equals `vb-prediction-2.txt` (52). `--dirs S/a1/st S/il-analyst-b/st`: 15 changed, 0 failing, 12 only new, 67/67.
- [R] `S/il-analyst-b/vpr` is what `frozen/b1` emits: 6 of 6 changed programs regenerated through the hook, byte-identical.
- [R] `selftest_cases75.inc` differs from snapshot A in whitespace only; `check.cpp`, `src/backend` unchanged.
- [R] The 21 new tests on `frozen/b1`: **21 of 21 as their `expect:` lines in C23 and 21 of 21 in C++20**
  (`S/audit-b/new21.{c23,cpp}.log`; error category and line only, `native-ok` not checked). Nine positives on a1: each
  `permission` at the line test-mutator-b's table gives (`S/audit-b/before-a1.log`).
- **Not reproduced:** the 27 Silicon runs of the self-test cases, the four fail-before controls by `strip.py`, the
  self-test count 4,838, the build and `format.sh`.

## Findings

1. **Should fix, before the commit (fail closed, not unsound).** `scripts/lint_viper.py` of the snapshot refuses Part B's
   own Viper: 17 of the 52 changed C23 files, one message each, e.g. `tests/memory/heap_loop_carry_and_free.c.c23.vpr:177`
   "an exemption term of a `forperm` leak row holds `offset_of(<pointer>) == 0` …"; the a1 file is clean
   (`S/audit-b/lint-b-c23.log`) [R]. Cause: the `kt` family of `carried_term_family` (lint_viper.py:5439) admits only the
   bare `block_of(P)!=block_of(ID)`. `check.sh`'s lint step cannot pass on `ca249124`. **The admission is not in the
   snapshot, so it is not audited.** It should admit exactly `((O!=null)==>(block_of(P)!=block_of(O)))` with one O in
   both positions and O not P, with must-refuse tests for: two different identifiers, O = P, `== null`, the test without
   the block conjunct. Stronger and cheap: require the term's guard to be the very guard of the token invariant of its
   `kt_` (what `exempt_check.py` checks); then the family list is no longer what the row's soundness hangs on.
2. **Should fix (evidence).** When this audit began nobody had run the 21 new tests on Part B's binary
   (`test-mutator-b-state.md`, "Next"; il-analyst-b's "Not run"). My runs above stand in for outcome and line; the harness
   run (`native-ok`, the twin rule) is still owed.
3. **Note (tool).** `nulltest_pairs.py` does not look at the statement or the polarity: it accepts the wrap on an `inhale`
   line or under a negation if the base had the conjunct there, and its "never X's own root" test knows the spelling
   `loc(member(P, k), j)` only (16 hand-made pairs: 15 as expected, the 16th a spelling the emitter does not produce) [R].
   Today's 594 lines are all in the five positions of item 4 above, so the result stands; if the tool is kept for the box
   runs it should name the admitted statement kinds.
4. **Note (invariant 2, site 3).** No program observes the null test between two parts: my controls `c4a`, `c4d`, `c4e`
   verify on a1 as well, as T-B says (member blocks are apart by their parents). The site is pinned by text only; a mutant
   that puts the bare conjunct back survives by construction. "As built" should say so.
5. **Note (`own_root`): accepted.** The conjunct is a1's, unchanged; the place's guard begins with the same root's null
   test (26194; `eb_1 != null` in `e1e2d_loop_owner_member.vpr:147`), so neither soundness nor a correct program moves [R].
6. **Notes, the same on a1 (not Part B's, fail closed):** `c10a` in `w10.c` (a global pointer null at function entry, given
   a block before the loop: `permission` at the call in the loop); `w2h` (a block allocated and freed inside each iteration
   through an outer local). A leak at a `continue` is reported at L170 in C and L168 in C++ (`w1g`).

## Not checked

The lint's C++ half and the lint diff of the snapshot (`guarded_disjointness_problem`: Audit LA's); Silicon over the 52
changed programs (the box's); predicate loops; `--strict-owner`; the vlibc source fixture; `doc/` for 19b (invariant 8);
whether `c10a`'s shape is already pinned.
