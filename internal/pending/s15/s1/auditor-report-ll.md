# Audit LL, report (snapshot l5, `623ec06b51`; 2026-12-25)

**Verdict: nothing blocking. Two should-fix holes: (1) a freeze moved too late passes the lint AND Silicon, and `s9.md` does not admit it; (2) conditional freezes and weakened rows pass, because `keys_of` ignores what stands around an `acc(..)`.**
The array freeze (method, call, count, rows), amounts, edges, landings and the share snapshots held. Neither hole is emitted today: each takes a fault of the lowering.

Line numbers are the snapshot's `scripts/lint_viper.py`. [R] = output I produced; probes `p1.py` .. `p14.py` beside this file; "base" = the base lint over the same altered text with the freeze taken out.

## Blocking
None.

## Should fix
1. **The freeze moved behind a store through the address** (`_freeze_problem`, 12517). [R] `st/cof_scalar_store.vpr` (a must-fail case), its row and `exhale` moved down behind the store `v_k__0.v_int := 2`: lint clean, "Silicon finished verification successfully" (`sil/b_late.vpr`; unaltered: 1 error).
   One alteration, and a write to a `const` object verifies. `internal/notes/s9.md` (S15 entry) admits only a freeze that is too EARLY, which fails closed; this side fails open and has to be named there at least.
   A cheap rule: between the allocation and the declaration's freeze (a) each cell of the local is stored at most once, (b) the local or a temporary of it is no call argument and no right-hand side, but of `zero_arr_*`.
   [R] over the 279 emitted programs with a freeze (`l4/vpr`, `l4/st/cof_*`), 428 frozen locals: no violation of (a) (421 have 1 store at most into a cell, 7 none) nor of (b). `b_late` breaks both [R: read in the text]. I did not build the rule.
   Left for the admission after it: a local whose first store is the forbidden one (`const int k;` without an initializer).
2. **A freeze, exit or row that is not the shape named** (`keys_of`, 12290; `assert_claims`, 12333; the count at 12537 counts conjuncts, not their form). `fz_accs` collects each `acc(..)` and the text around it is not read. All pass [R]:
   - freeze: `exhale (false ==> acc(v_k__0.v_int, write / 2)) && (false ==> acc(..d_int..))`, also with a ternary, `let`, `forperm` or `!`; a structure's leaf and an edge freeze too;
   - its `internal` row and an exit's row: `!((perm(X) != a && false && perm(X) != a) || ..)`; the liveness row `perm(L) == none || perm(L) == write`;
   - an exit's `exhale` with `false ==>` or `&& false` (the base passes these exits too; the freeze and its rows are new and blanked for the older rules, so nobody else reads them).
   Silicon [R]: the conditional freeze alone fails at the exact exit row (`sil/c_cond`); with that row weakened too, the must-fail program verifies (`sil/d_cond_weakrow`). Where no exit is reached the first alone may be enough [I].
   **Fix, one place:** in `keys_of`, every conjunct of a statement that is no `forall` (`_flatten_and`, `_strip_wrap`) must be exactly one `acc(..)`; `assert_claims` goes through it. [R] prototype in memory (`p13.py`): 299 texts, 0 false alarms; the freeze, row, liveness and exit samples tried are all refused.
3. **No mutation class for either**: `freeze-call-moved` moves only up. Add: the freeze moved behind the next store or call; a freeze made conditional; a row's term weakened.

## Notes
4. An exit of a frozen scalar or plain structure dropped whole (fall-through, `continue`) passes; so does the base; older admission (`s9.md`, "The scope-exit gate covers less ..."). A dropped landing exit is refused. The S15 entry could say that a frozen local gets no more here.
5. Older gaps, same in the base: the local reassigned behind its freeze (`v_k__0 := v_a__2`); a loop's entry, invariant or edge row dropped; an entry or edge row at `write - write / 2`, `epsilon`, a `kl_` amount or over 2 of 3 slots; a jump to another `switch`'s break label.
6. The share snapshot also accepts the guard cut to its last conjunct, no guard where the lowering writes one, and one of the two lines without the cap. The amount never exceeds what is held, so each fails closed [I]. An `owns` atom's amounts capped pass only if its two `== write` rows are weakened to `> none`; that passes without the cap and in the base too [R].
7. The map entry of `fz_arr_T`'s call may carry any category (`permission` passes); only a missing entry is refused. A trusted tag above the method with a blank line between passes; the body stands, so nothing is assumed.

## What held [R]
- Method: body dropped, tag, each clause dropped, each `requires` at the half, each permission `ensures` at `write`, clauses or statements added, other `decreases`, second method, method without a call: refused.
- Call: other count, array, type, spelling, in an `if`, dropped, doubled, the old quantified `exhale`s: refused. Rows dropped, at the half, over 2 of 3: refused.
- Scalar freeze: dropped, doubled, in an `if`, other local, one field, split, every other amount, with the liveness: refused. In front of the initializer's store and its row: passes, as admitted; between row and store: refused.
- Exits: wrong amount before or behind the freeze, in landings, in the second block, exhale and row disagreeing, a leaf or row missing, exact row altered or moved: refused. Edge freezes dropped, late or of another local, a `case` label behind the freeze: refused.
- Loop rows at `write`, `write / 4`, `1/2`, `wildcard`; invariants at every other amount tried: refused. Snapshots: other fraction, receiver, field, comparison, a place's snapshot, no freeze before the loop: refused.
- Rules of today: 120 base programs, 1772 alterations: none passes the new lint that the base refuses. By reading, the view changes only where a freeze, a pinned method or a share snapshot was accepted.
- No false alarm: the 279 emitted programs with a freeze are lint clean.

## Not reached
`check.cpp`'s `frozen_rules` (the VIR's guard against 1); `copy_arr_*` into a frozen array; the suites (not run); `lint_mutate.py` and the tests were read in part. Verifier runs: 5, none left running.
