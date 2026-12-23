# lint-owner report 3 (S11 session 1): value-flip verifies; the rule is written, 2026-12-21

## Outcome

- **The prediction holds for one program shape and failed for the one the suite has.** `value-flip-tk` makes a
  must-fail program VERIFY (so T-L row 3 applies and the rule is written), but **`twin_about_zero.c`, now
  `tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c`, does not detect it** (see "For the
  orchestrator", 1).
- **Rule written:** `lint_cell_place_chains` in `scripts/lint_viper.py` (a G rule, comment says why), tests
  `CellPlaceChainTests` (11) in `scripts/test_lint_viper.py`, fixture `scripts/testdata/s11/cell_chain.vpr{,.map}`
  (the sub-step 3 emission of `twin2.c`, paths shortened). It refuses every read-chain mutant; it says nothing on
  S/base/vpr + S/base/st and nothing on the il-analyst's sub-step 3 regeneration.
- **One departure from your wording, clause (iii)** (see 2). Audit LA has not read the diff.

## Silicon outcomes [R] (one run at a time; logs beside each .vpr)

Probes under `$S/lint-owner/`. "error" = the expected error of the probe, at its own line.

**Hand-made text** (frozen base emission + the spike's cell place + arms by hand):
- `arm-twin/` (`twin_about_zero.c`): unmutated 1 error (invariant-entry L25); all six mutants not run here are
  covered below. `value-flip-tk`: **still invariant-entry L25** (not verified); `value-drop`, `frame-drop`,
  `flag-drop`: invariant-entry; `flag-flip`: uninitialized + invariant-entry; `frame-flip`: permission +
  invariant-entry.
- `arm-twin2/` (`twin2.c`: the cell from a declared function, so the function holds no block token): unmutated 1 error
  (invariant-entry L13); **`value-flip-tk`: "Silicon finished verification successfully"**; value-drop, frame-drop,
  flag-drop: invariant-entry; frame-flip: permission L13; flag-flip: uninitialized L13.

**Real Part A text** (`real-sub3/`: emitted by the il-analyst's copy of the sub-step 3 binaries,
`il-analyst-a/snap-sub3`, checksums verified; not the frozen/a1 you named, which did not exist):

| mutant | twin2 (no token) | twin_about_zero (suite's twin) | invariant_read_wrong |
|---|---|---|---|
| unmutated | invariant-entry | invariant-entry | check L31 |
| value-flip | **verified** | invariant-entry (not detected) | invariant-preserved + check |
| value-drop | invariant-entry | invariant-entry | check |
| flag-flip | uninitialized | uninitialized + invariant-entry | uninitialized + check |
| flag-drop | invariant-entry | invariant-entry | check |
| frame-flip (rerun) | permission | permission + invariant-entry | permission + check |
| frame-drop (rerun) | invariant-entry | invariant-entry | check |

The first `frame-*` runs also edited two "values kept" rows (the battery took a row without `q == B` for a framing
disjunct: fixed). `frame-*` were run again on all three files; the table holds the reruns.

## The rule

A *condition* is the `&&` chain around `(kv_<tag> > none)` / `(kd_<tag> > none)`, up to the first that names a token
ghost, holding an equality `q == X`. For a tag with `tk_<tag>` (or any condition naming a negated ghost):
(i) it names exactly `!tk_<tag>`, and `X` is the pointer `tk_<tag>` was taken of; `kv` selects `q.v_T` or is a framing
disjunct, `kd` selects `q.d_T`; (ii) every value arm's condition is a disjunct of a framing `assert`; (iii) every
framing disjunct **of a read that has a chain** has its value arm; each flag arm's condition is a value arm's.
A negated ghost beside a range amount (`kav_`/`kad_`) is refused. Text with no such amount is not judged.

Proofs [R]:
- `lint-owner/rule_only.py` (the rule only adds, so this is the whole difference from the base lint): S/base/vpr +
  S/base/st, 17498 files (107 with a `tk_` name): **0 problems**. sub3-vpr + sub3-st, 5459 files (106 with cell
  conditions): **0 problems**.
- Full new lint over the 38 + 30 changed files of sub3 (V-A): **106 files clean** (`real-sub3/lint-va.log`).
- Battery with the rule over the three real files: frame-, value-, flag- mutants and every single read-chain
  occurrence **refused** (drop-tk 15/15, flip-tk 15/15, six classes 18/18). Rows of the place stay clean, as before.
- `CellPlaceChainTests`: 11 pass; with the rule switched off, 24 failures.
- The whole of `scripts/test_lint_viper.py`: see "Full test file" at the end.

Limits (by design, stated so Audit LA reads them): conditions are compared per method, not per loop, so a single
line's condition that differs only in an apart conjunct while another loop holds the same text is not seen; (i) still
catches every change of the token ghost on any single line.

## For the orchestrator

1. **The suite's about-zero twin does not test what its header says** ("a lost arm of the cell place would make it
   verify"). In it `r = &s->b` of a `malloc`'d `s`: the member's block is not known to differ from `s`'s block, so `tk`
   is undecided and Silicon also walks the branch where it is true, where the flipped arm reads the cell and the error
   stays. `$S/lint-owner/arm-twin2/twin2.c` is the detecting shape (a cell from a declared function, no token held;
   `value-flip` verifies on it in the real text). Recommend: the test-mutator re-bases that twin on twin2.c (or adds
   it), and corrects the header's claim. Not mine to edit.
2. **Clause (iii) narrowed.** As worded it refuses correct text: a framing condition names every place of the field,
   also for a read that has no chain (an element of a local array, read at its place under a bounds test): 4 refusals
   on `heap_char_loop_local_array.c` and its `_wrong` twin. A read without a chain yields no dummy, so (iii) now asks
   for the value arm only where some conditional with a place's amount selects the same `q.v_T`. If you want the
   strict wording, the rule cannot be written without refusing those four.
3. A second shape the real text has and the hand edit lacked: framing disjuncts in the prior of a later clause's
   `invariant` line (103 refusals before the fix). Admitted as operands of `||` or consequents of `==>`.
4. Phase 2 still to do on the frozen Part A text: the lint over V-A again, the whole battery, the read-chain runs.

## Full test file

On the final code [R]: `CERASTES_JOBS=1 python3 scripts/test_lint_viper.py`: **2562 tests, OK** (1623 s;
`lint-owner/test_lint_viper.log`); `scripts/test_lint_mutate.py`: 103 tests, OK; `scripts/format.sh --check`: 139 files
conform. `scripts/test_run_tests.py` not run (no harness change). An earlier run of the lint tests, on the rule's first
version, was stopped by me after the rule changed (its process group killed, nothing left).

## Frozen Part A (`frozen/a1`, `a1/`), seen while finishing [R]

- The rule alone over `a1/vpr` + `a1/st`: 17594 files (200 with cell conditions), **0 problems**.
- `twin2.c` emitted with the frozen binaries is **byte for byte** the sub-step 3 text, so the table above holds on the
  frozen text for it, and the fixture is current.
- **T-L row 1 is met by T-C's fix, not by anything above:** edg-backend's `a1/changed-lint.log` has **28 problems in
  4 files of 148** (`tests/memory/heap_array_loop_range_maybe_null.c` and `negative/..._wrong.c`, both modes), and
  `changed-lint-base.log` has the same 28: the whole-block loop place's guard gains the disjunct
  `!((!(((p == null) ? 1 : 0) != 0)) && (block_of(p) == block_of(B)))`, which `loop_place_guard_problem` does not
  know, so its `forall` lines fall to "outside the shapes of decision 0059". It needs the admission (mine); not
  started.
