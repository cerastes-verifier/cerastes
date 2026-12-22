# lint-owner (S11 session 1), phase 1: which rules read what Part A changes

Read first: `$S/briefings/common.md`. Role `lint-owner`: report `$S/lint-owner-report-<k>.md`, state
`$S/lint-owner-state.md`, scratch `$S/lint-owner/`. **Machine share: you, the il-analyst and the auditor share 1 verifier
run; every lint run with `CERASTES_JOBS=1`.** You own `scripts/lint_viper.py`, `scripts/lint_mutate.py`,
`scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/viper_tokens/` and its test, `scripts/testdata/`, and
`$S/tools/lint_battery.py`.

**Read:** plan §2 (19a, 19b, table T-L), §3 (your bullets); record 0067 (the lint's scope and rules) and the rows of
record 0065 on the lint; `internal/pending/s11/planning/cold-read.md`; one pair of `internal/pending/s11/planning/spike2/`
(`s01_member_local_unit.new.vpr` against `spike1/out/s01_member_local_unit.vpr` where it exists) and of `spike4/out/` to
see the text that will come.

**Phase 1 is read-only in `scripts/`.** Deliver `$S/lint-owner-report-1.md`:
1. **Every lint rule and every lint test** that reads a loop place's guard, a cell place's conjunct (`kv_`, `kd_`, `vs_`,
   `ds_` of a tag), a `tk_` ghost or a token-place disjointness (known: `lint_viper.py` about 5415, 13218 to 13290, 15050 to
   15360, 15677 to 15870; `test_lint_viper.py`; `testdata/`), how you searched, and for each: what it accepts today, whether
   Part A's new text (a cell-place conjunct under `(B != null) && (!tk_<tag>) && ...` for a tag that also has a whole-block
   place) passes it, and what would have to change, as **positive identification** (`!tk_<tag>` only as the token ghost of
   the place's own variable).
2. The same list for Part B's text (`(O != null) ==> (block_of(X) != block_of(O))` at token-place guards, in the leak row's
   alias guards about 5415, in the pairwise guards; the tested name the other root).
3. **`$S/tools/lint_battery.py`**: the mutants of T-L over a given `.vpr` (`!tk` dropped from one conjunct of a cell place;
   `!tk` turned into `tk`; the `tk_` of another variable; a cell-place row outside its guard; the null test's antecedent
   dropped; the wrong root tested; the place's own root tested), each mutant one edit, written to an output directory with a
   manifest, then the lint over them and a table: refused by which rule, or clean. Test it on the hand-edited Viper of
   `spike2/` and `spike4/` with the **base** lint (from `$W/scripts` as it is), and report what the base lint says of the
   unmutated edits: that is the first evidence for T-L.
No rule is written in this phase. Hand back.
