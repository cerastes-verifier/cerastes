# lint-owner-m3 (M4.6 session 7): Part M's lint rules: Audit ML's blocking item, then the port

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `lint-owner-m3` (lint-owner-m2 ran out of context):
report `$S/lint-owner-m3-report-<k>.md`, state `$S/lint-owner-m3-state.md`, scratch `$S/lint-owner-m3/`. **Machine share
1** (`CERASTES_JOBS=1` always). Read: `$S/lint-owner-m2-report-1.md` and `$S/lint-owner-m2-state.md` (the rules as
built, the diff `$S/lint-owner-m2/part-m.diff`, its twins and classes), `$S/auditor-ml-report-1.md` (Audit ML:
**BLOCKING B1**, should-fix 1 and 2; its escapes are in `$S/auditor-ml/esc/`), `$S/go-m-lint.md`.

**Phase 1, in a private copy** (edit nothing under `$W/scripts/` yet: question 654's lint change there is under audit
and not committed): `$W/scripts/` now equals the snapshot `refs/tmp/m4.6-s7-g` (654's final code). Make
`$S/lint-owner-m3/tree/` = `git -C $W archive refs/tmp/m4.6-s7-g scripts` extracted, apply `part-m.diff` (resolve any
conflict by hand; lint-owner-m2's tree2 was cut from an earlier state of 654's code), then:
1. **B1:** in a Part M program with neither globals nor literals, a clause added as the first row of `program_start`
   (one that names neither formal nor `ARGV_LIVE`: `ensures false`, a second share of `argv`) lints clean, and Silicon
   then verifies must-fail programs (`$S/auditor-ml/esc/g01_vacuity_ens_false_first.vpr`,
   `k12_store_second_share_both.vpr`). Close it by positive identification: rule P accounts for **every** clause of
   `program_start`: the rows the globals', literals' and read-only rules claim, then exactly the thirteen argument rows,
   then `decreases _` compared as text (Audit ML should-fix 2); any clause no rule claims is refused, in each of the four
   cases (globals, literals, both, neither). State in the rule's comment which rule reads which rows in each case
   (should-fix 1), with a test per case.
2. Twins (each with its ablation: the twin fails when the new check is removed) and a mutation class that adds a row
   naming neither formal nor `ARGV_LIVE` at the head and between the rows of `program_start`, run on
   `scripts/testdata/part_m_args/` (argv_loop, argv_pass, argv_offset, argv_nullptr and the others): 0 clean mutants.
   Every escape file of `$S/auditor-ml/esc/` that the audit reported refused stays refused (run them all; list any that
   changes).
3. Report 1 (the diff of your fix alone on top of part-m.diff, the twins, the class counts, the escape run) and hand
   back. An auditor reads the fix (a scoped re-read).

**Phase 2, the port** (when the orchestrator says 654's commit has landed): apply your combined diff (Part M's rules +
the B1 fix) to `$W/scripts/`; then the proofs of `go-m-lint.md` item 4 on `$W` (the four lint test files; `lint_viper.py`
over `$S/base/st/*.vpr`, `$S/base/vpr`, `$S/m3/st/*.vpr` (Part M's self-test outputs) and the Part M regeneration (`$S/m3/vpr`
holds the whole regeneration with the new `main_args_*` files): 0 refused; the `arg-*` battery; `lintcmp.py` against
654's commit: 0 newly refused real files). Report 2 and hand back.
