# The cold read of S16's plan (2026-12-22)

A read-only Plan agent's report on the first draft of `.claude/plans/s16-leak-receiver-lend.md`, saved verbatim.
P = the draft's line numbers (not the committed plan's); L = `src/vir/lower.cpp` at `119d3d93`. What the plan took
from it: blocking 1 became the owner's answer 781 (lane A builds both sides); blocking 2 and 3 and the should-fix
items are in the plan's text (T-C1's rows, the il-analysts' files and the landing, T-B's known sites, F1's twin,
Commit R2, the sweep's triage). Nothing was built or run for it.

---

Cold read of the S16 plan: three blocking items, the first a soundness gap in rule A. Nothing was built or run, and I wrote no file.

Paths: R = `/home/mborland/Documents/cerastes/cerastes`, L = `R/src/vir/lower.cpp`, P = the plan file (its line numbers).

## BLOCKING

**1. Rule A is unsound across two verified units, and its "Sound: nothing is dropped any more" (P 167) is false.**
- [R] For every function, body or not, the covered site's conjunct is `true` in the postcondition (L 9517-9521), its return rows stand under `false` (L 24385-24390), and it exempts nothing (L 24002-24007).
- [R] So a verified body proves nothing of `*r == NULL || owns_block(*r)` where the cover is false; it is only reported if it still holds a block (`R/internal/decisions/0055-owning-fields.md` 186-188).
- [I] Example: `make` with `requires owns(g)` that returns `&g`, where `g` holds a pointer whose block it does not hold, verifies in its own unit.
- [I] After lane A, the unit that only declares `make` (`R/src/vir/vir.h` 1201-1203, "declared here, defined in another unit") inhales that block's token under `!cov`, so `free(*r)` verifies there. Today it is `permission`.
- [R] M4.7 closed the `static`-local variant of this hole by refusal for this reason (`m4.7:internal/decisions/0076-function-pointers.md` item 8, "A handed-out local is refused", (A) and (B)).
- [R] P 61-64 lists 782 as "fail closed or without soundness content"; it has soundness content.
- The plan should give T-A the question "what does a body prove of a covered site where the cover is false", with a row, and make rule A choose one of:
  - (a) the same `!cov` form on the body's side (L 24387, 24004, 9517); V-A then grows to every `where()`-style program and §4 applies;
  - (b) the refusal at the declaration (782's fallback);
  - (c) A as written, with the two-unit limit stated beside question 726.
- That choice is the owner's, before Commit R.

**2. T-C1 (P 230-235) has no row for "both texts give the same verdicts" on a row.** [I]
- It is the likeliest outcome for some rows: `p1` and `p2` verify under both texts (`R/internal/pending/m4.6/s9/audits/auditor-report-q-1.md` 66), and only `p3`, `p4` and `w8k` are known to differ.
- Row 1 needs the own amount to be worse and row 2 needs the pre-668 text to be worse, so "no difference" is outside the table and a stop.
- Add: "no difference: the row keeps the own amount (no change)", and "the outcome differs by kind of group or by mode: split the row by it, else the own amount".

**3. Nobody may edit the self-test registration, the floor, or an older case's text pin.** [R]
- Each lane's il-analyst owns "its own `.inc` and nothing else" (P 283, 393-394).
- A new `.inc` needs two lines in `R/src/viper/selftest.cpp` (the include after 1622, the `define_…_cases()` call after 2089) and `VIR_CASES_MIN` (`R/scripts/check.sh` 164). S11's Commits 1 and 2 changed both, and Commit 1 also changed a pin in `selftest_cases47.inc`.
- `R/.claude/agents/orchestrator.md` 89-92 forbids the orchestrator `src/` and `scripts/`, and edg-backend's list (P 389-392) does not hold them.
- Say that each il-analyst adds its two lines to `selftest.cpp` in its lane, and may change an older case's text check only where the pinned line is exactly its V rule's change (listed). Name who joins `selftest.cpp` and `check.sh` at landing.

## SHOULD FIX

1. **T-A, the wf method.** [R] The pairwise assert of a contract without a body (L 36068-36101) is not under `!cov`. [I] With an owning field on both the parameter's and the result's structure, the contract fails its own check before and after lane A. Add the row "unchanged, pinned", and a test of that variant, or an agent reads it as "needs a new kind of row: stop".
2. **Rule A's `cov`.** [R] `closure_cover` returns at the first matching output atom (L 24330-24349). P 163 says "over the output atoms": say it is the disjunction, or have T-A show that only one can match.
3. **Lane A's correct program.** [I] "frees `*p` and `p`" (P 289) cannot verify: the contract gives no block of `r`, and a contract without a body may not give both (0055 158-165). The correct program frees `*p` only; Commit 1's acceptance depends on it.
4. **F1's twin sentence (P 141-142) is wrong.** [R]
   - The `twin:` line is in the pin itself (line 3) and names `heap_loop_null_root_receiver_nonnull.c`, which has none.
   - After the flip, `nonnull.c` has no negative twin; the pin is its only one, which is a header error (`R/tests/README.md` 908-917).
   - Name a new twin for `nonnull.c`, and drop the flipped file's own `twin:` line.
5. **T-B "Known" (P 212).** [R]
   - Add L 26750 (a place against every local cell; that root is never null, and no row names it).
   - Add L 27365, 27374 and 31570 (under the other side's guard: row 2).
   - `loop_places` ends at 26770, not 26620 (P 53).
6. **M4.7 line numbers and the Merge M notes.** [R]
   - "its `lower.cpp` 12504 to 12666" (P 32) are the merge base's numbers; on `m4.7`, `may_cover` is near 12534 and `cov_of` runs from 12560 to about 12631.
   - The notes should name 0076 item 8 (B), whose stated reason ("the lowering drops the block of a covered output") goes away with lane A.
   - They should also name `fnptr_ext_<k>`, a trusted method without a body that lane A's form reaches.
7. **Lane C's scope is stated three ways** (P 51 "inside `own_param`"; P 52 "13660 to 13705"; P 326 "and its helpers"). [R] M4.7 inserted `less_kept_statics` between L 13673 and 13674 and one line after L 19045 and 19114. Say that the helpers and both `E m` lines are read only.
8. **T-C1's pre-668 binary.** [R] `3ed5d389^` differs from the base by S11's lowering commits too (`053f1695`, `b9c66632`), though the submodule pins are equal. Keep the probes free of loops, or attribute each difference.
9. **The lane-build recipe.** [R] `process.md`, "From M4.6 session 9", point 3 (285-292) is advice only. The recipe is `R/internal/pending/m4.6/s9/briefings/il-analyst-668b.md` 13-18, with `…/m4.6/s8/reports/edg-backend-base-report-1.md`.
10. **The sweep (P 330-333) has no triage.** [I] An appended predicate puts the whole file in exhale mode 2, so a file may fail the same way on both binaries. [R] `heldgroup_lend_strcpy_into_range_param_wrong.c` is the load-sensitive test M4.6 moved to `tests/long` on its branch (`2647c807`); it is unfixed on this base.
11. **No Commit R2.** [R] C1's rows and C2's test are not known at Commit R (hour 3; T-C1 and T-C2 run to 4.5). The record would cite the plan's table (invariant 6). S11 had a Commit R2 (`cd75cad7`).
12. **Unassigned work.**
    - `R/internal/encoding.md`: lane A's paragraph ("The cover", 903-905) and lane C's. [R]
    - Which tree's lint a lane's proof runs: the lint-owner works in `s16`. [I]
    - Which worktree each test-mutator writes in. [I]
    - The lint-owner has no share of the 4 runs (P 400-401), and two audits share one run with edg-backend. [R]
    - New and changed self-test cases through Silicon before the commit, as S11 did. [I]
13. **Process.**
    - "M4.7 goes on from 800" (P 56) binds a live session that reads nothing of `main`: make it an owner step. [I]
    - Step 0's "V-B's base times" (P 273) contradicts §4's "back to back". [R]
    - The rewritten handoff must not repeat §4's "one holder of `lower.cpp` at a time". [R]
14. **Budget: 41,795 bytes.** [R] Cuts with the least loss, about 2.2 KB:
    - §8 to three lines (1,308 bytes now);
    - "Verification, end to end" (459 bytes; restates Acceptance);
    - P 38-42, S11's count detail (566 bytes; the cited report holds it);
    - P 16-17 on question 672 (203 bytes).

## CONFIRMED

All [R] unless marked.

- **A, the mechanism.**
  - An `owning` parameter adds `p == NULL || owns(*p)` to `requires` and `ensures` (`R/src/backend/encode.cpp` 9013-9022). The atom is implicit only when the function has an output amount (24952-24963).
  - `cov_of` (L 12547-12553, 12586-12588) gives `p != null && p == r`; with `char **` the pointee types differ and the clause stays.
  - For a function without a body only L 9517 drops anything; L 13072 and 13228 already use `!cov ==>`, and the wf path returns at L 9508.
  - "No body" is `Function::body == nullptr` with `trusted_reason`; `pure` and predicates are separate kinds, and a lemma has a body.
  - vlibc has no `owning` trusted contract, and no test or doc example has the shape by a rough search.
- **A, line numbers.** Every number of P 26-33 and T-A's six `cov_of` callers are right.
- **B, the premise holds by construction.**
  - `gv` starts as `root != null` on the very expression kept as `lroot` (L 26186/26194; 26477/26528/26537).
  - Every later write is an `and_` (L 26209, 26543, 26559, 26582, 26750, 28209, 28235, 28287).
  - A derived root is a snapshot variable (L 25734-25745).
  - L 26213 and 26563 are null-tested; `apart_unless_null` is at 25952.
  - No golden holds loop Viper; goldens are in `annotations/` and `il/` only.
- **B, S11's numbers.** 122 / 95 / 27 / 117 / 2 / 3 / 9 / 7 / 2 match `edg-backend-b-report-2.md` 52-73. The hand edit and "no vacuity twin" match `il-analyst-b-report-1.md` 86-92.
- **C.**
  - `own_param` is L 18995-19015.
  - The driver's test is `R/src/driver/silicon.cpp` 56-59 and 88-91; `predicate ` lines come only from `R/src/viper/emit.cpp` 504 and 509.
  - There are 134 `heldgroup_*` files, none with a predicate.
  - All 102 tests of the 668 commits are `heldgroup_*`, so V-C empty rests on 668's byte identity. [I]
  - Audit Q's S1 is at 65-70 as cited; record 0075's amendment starts at 261 and runs to about 308.
- **Branches.**
  - `closure_cover`, the L 9517 site and `own_param` are textually identical on `m4.7`.
  - `may_cover` returns true for an `owning` parameter's atom, so the hole is open there and the fix composes.
  - `m4.6` does not touch `lower.cpp` or record 0075 item 9.
  - `selftest_cases77..79.inc` are free on all three branches; `m4.7`'s 75 collides with main's.
- **Floors.** `VIR_CASES_MIN=4838` is a minimum (`check.sh` 164-173). `test_run_tests.py` holds only `VIR_CASES_FLOOR = 2448`, which S11 never touched, so the "pins" joins are no-ops.
- **Other.**
  - Every cited tool, briefing and script exists.
  - The owner's answers to 671 and 763 are in `main`'s handoff §8.
  - S16 is a free row name.
  - `main` is at question 772 and `m4.7` at 732; `m4.6`'s committed files reach 681 (683 in commit messages; 684 not found).

## NOT CHECKED

- Nothing was built, regenerated or run: the claim in item 1 that the body verifies, and the wf failure of the structure variant, are from reading.
- The box and its lanes.
- `R/scripts/lint_viper.py`'s rules (`lint_held_lends`, `loop_place_guard_problem`), so which new lines the base lint refuses.
- Whether `3ed5d389^` builds.
- Whether C1 fits inside `own_param` alone.
- The handoff, `plan.md` and `questions.md` texts that §8 promises (not written yet).
- The M4.7 worktree's uncommitted files.
- The time boxes against real build and regeneration times.
