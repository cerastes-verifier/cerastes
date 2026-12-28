# il-analyst-v2 report 1 (M4.5e3 s4): Commit 5's checker and cases (F3) are final

W = the worktree, S = W/build/m4.5e3/s4, M = S/il-analyst-v2.  Counsel calls: 0 of 3.  Commit 6 not started.

## CHECKER F3 FINAL: self-test 6,005 lowering cases, 1,930 rejection cases, 0 problems (the floors for check.sh)

## Changed since il-analyst-v's report 2
- `src/viper/selftest_cases109.inc`: `fqm_lower_global_array_argument` keeps name and program and is now a lowering case that fails `permission` at the
  quantifier; its comment names question 1984 (owner: (a)).  No other case there changed.
- `src/vir/check.cpp`: record 0082 item 10 is built (the one-line refusal is gone).  `whole_array_use(g, k)` walks every quantifier of the callee's `requires`:
  each argument of it that mentions the formal is the bare formal (else "takes that parameter otherwise than by itself"), and no read of it in the body is
  unindexed by the bound variable (else "reads it at an index that does not name the bound variable"; `*a`, `a[0]`, also `a[n - 1]`).  It applies to any
  whole array `array_argument` admits, so F2's members get it with no further code.
- `src/viper/selftest_cases113.inc`: the refusal `fqg_rej_application_quantified_callee` (a new case of this session) is replaced by
  - `fqg_app_quantified` (verified), `fqg_app_quantified_no_fact_fail` (x_appqrow: `precondition`, the callee's clause in `f__wf`);
  - `fqg_app_quantified_ensures` (verified), `fqg_app_quantified_ensures_fail` (the `ensures` applies `first(g)` without stating the clause: `precondition`);
  - `fqg_rej_application_quantified_offset`, `_fixed` (`a[0]`), `_deref` (`*a`).
  Counts: 35 `fqg_*` lowering cases, 14 `fqg_*` refusals.

## Corrections of NEW cases after a first run (question 160, one each)
1. `fqg_app_requires` (+ its `_fail`, one program): the callee took `reads(g)` and did not give it back; `ensures reads(g)` added.  (il-analyst-l2's run showed it.)
2. `fqg_app_quantified_ensures`: expected verified, got `precondition` at the `f__wf` row "`true && true ==> (forall q0 .. hvq_..__GB_g__0_post(q0) >= 0)`":
   the reason is that the `ensures` applied `first(g)` with nothing about the elements of `g` stated before it.  The quantifier now stands first; the
   uncorrected form is `fqg_app_quantified_ensures_fail` (with the right values written), as ruled.
3. Not a correction: two `fqg_app_old*` cases I drafted were refused by check_program ("an application of a `pure` function under `old`", 0062 item 4,
   existing rule) on the first self-test run and removed; no Silicon run, nothing built for them.

## Evidence (all run)
- Build -Werror; `scripts/format.sh --check`: 184 files conform.
- Self-test (M/st2): 6,005 / 1,930, 0 problems; the 11,938 files of S/base/st byte-identical.
- Silicon: all 35 `fqg_*` lowering cases and `fqm_lower_global_array_argument` at their rows (first run M/sil.log 35 passed, 1 failed = correction 2;
  M/sil2.log 4 passed = the four `fqg_app_quantified*`).  Every other emitted file was unchanged between the two.  No must-fail verified.
- Planted (x_appqrow): `fqg_app_quantified_no_fact_fail.vpr` with its line 114 (the clause's row) replaced by `assert true` verifies (M/plant/), so only that
  row refuses the wrong contract.
- `scripts/lint_viper.py` (lint-owner2's current): the 36 files clean.  An earlier run, minutes before lint-owner2 wrote its last version, refused the
  item 10 site quantifiers (10 problems).
- Real driver (M/probes): q_ok.c verified (item 10 in `requires` and `ensures`); q_bad.c `precondition`; q_fix.c, q_deref.c, q_trail.cpp refused
  `unsupported_annotation` by the encoder at the application's line; `a + 1` / `&a[1]` in the callee's own clause are already refused in a `pure` contract
  (q_off.c, q_off2.c), so refusal (i) is reachable only through a trailing argument such as `a != nullptr`; arrow.c (`a->x`) refused by the encoder.

## For the orchestrator (nothing blocks)
- Seen, not changed: a pointer argument used as a value in the body over a global array in a contract (`a != nullptr && ..`) is accepted, as for a
  pointer parameter today, and is right (M/probes/val.c verified, val_bad.c `postcondition`).  Code over a named array refuses it (0061 item 4).  It has no
  row of its own in the plan's §2 table and no test; I would leave it and give the test-mutator the pair to pin or keep.
- Item 10 refuses `a[n - 1]` / `a[0]` in the callee's clause as briefed; il-analyst-l found the lowering carries them (only `*a` needs refusing), and a written
  quantifier over `g` accepts them.  Widening is an M8 candidate, not built.
- `S/il-analyst-v/arg-table.md`'s list for edg-backend is updated (item 10 built; `p->x` stays refused).
