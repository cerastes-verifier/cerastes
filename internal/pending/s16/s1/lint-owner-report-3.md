# lint-owner report 3 (S16 s1, phase 2): T-L on lanes B and C

**Outcome.** No mutant of lane B or lane C is blocking: every one lints clean on the base lint and no must-fail twin
verifies with any of them, so they are listed, no rule. **Found on the way: the base lint refuses four of lane C's new
tests and self-test cases, so `check.sh` would fail at lane C's commit.** Both causes are older (the base binary does the
same); a trial fix lints them clean and is NOT applied (Audit L is reading `scripts/`). Nothing under `scripts/` changed
since report 2.

`S` = `build/s16/s1`, `L` = `S/lint-owner-2`. "Base lint" = `HEAD`'s `lint_viper.py`, copied to `L/baserepo`. [R] = read
in code or output of this session.

## 1. Lane B (19d), binary `frozen/b1`
- Base lint over the changed and new files: clean, run by edg-backend (report 4: 234 suite files, 61 self-test) [R in
  that report, not rerun]; the 10 twins' Viper here: 0 problems [R].
- Battery (`recv`), 10 must-fail twins, c23: **612 mutants, all clean** (`L/b/bat/*/results.tsv`).
- Silicon: 25 runs (4 controls, 21 mutants with every conjunct of the file changed at once, `L/b/p/`), `L/b/sil.log`.

| mutant | base lint | twins run | result |
|---|---|---|---|
| antecedent dropped (the base's own text) | clean | 0 (base outcomes, test-mutator-b report 1) | every twin reports errors, none verifies |
| `O == null` | clean | 10 | none verifies |
| the place's own root | clean | 9 (`global_wrong` has no such form) | none verifies |
| a third root | clean | 2 (`loaded_wrong`, `two_vacuity`; the others have no third root) | none verifies |

Of the 4 twins with a control, `null_write` reports the same single error under `O == null` and own root (it does not
notice them); `loaded_wrong`, `two_vacuity` and `vacuity` report an extra error, so those mutants would fail the suite.
For the twins without a control I compared nothing.

## 2. Lane C (the two texts swapped), binary `frozen/c2`
- Base lint over the 26 new tests (52 files, both modes) and the 23 `s16c_*` cases: the refusals of §3 only. No older
  self-test file of c2's run differs from base [R].
- Battery (`lend`), 13 must-fail tests, c23: **31 mutants, all clean** (`L/c/bat/results.tsv`).
- Silicon: 6 runs (`L/c/sil.log`), each of `pred_reads_cell_int_ro_keep`, `alias_reads_int_ro_keep` (plain to own),
  `alias_reads_holder_callee_wrong`, `pred_reads_kept_call_abort_vacuity`, `alias_reads_kept_loop_abort_vacuity`,
  `alias_join_wrong` (own to plain): **none verifies**; each reports a permission-class error at the call or the
  contract. No controls (the budget). As expected: both texts are sound.
- A first batch of the same 6 did not run (relative paths: Silicon "cannot find file"; `L/c/sil.relpath.log`).

## 3. Older false refusals that block lane C's commit
| refused by the base lint | why | older? [R] | trial fix |
|---|---|---|---|
| `heldgroup_alias_reads_holder_callee{,_wrong}.c`, both modes (8 lines) | an empty case split `if (v == p) { }` between a holder's rows and its call is read as a branch (`ro_boundary`) | the same on `frozen/base` (`L/c/basegen`) | `ro_boundary`: `if (NAME == NAME) { }` is no boundary |
| `s16c_t_return_in_loop`, `s16c_t_loop_continues` | `lint_predicate_loops` calls `viper_loops` without `blank_ok`, so a loop whose literal rows were blanked is "a while the lint cannot read" | a C program with a predicate, a literal and a loop, no lend, on `frozen/base` (`L/c/p/predloop.c`) | pass `blank_ok=True` there |

Trial copy: `L/c/fix/lv_c.py` (diff against `L/baserepo/scripts/lint_viper.py`: the two hunks above; it does not have
report 2's changes). With it: lane C's 52 files, the 23 cases and the reproducer lint clean (only the no-MANIFEST line)
[R]. **Not written yet:** their tests, `lint_mutate` entries, and the three test scripts' run. The first hunk loosens a
read-only rule and the second makes a predicate rule read more loops: both want Audit L or a re-read.
Other calls of `viper_loops` without `blank_ok` (7 more) were not probed.

**Decision for you:** apply both once Audit L is done (my recommendation: yes, with their tests; about 40 minutes,
the test scripts alone take 35), or have il-analyst-c3 / test-mutator-c reshape the cases and tests (the older
refusals then stay: a line in `m8.md`).

Runs: 25 + 6 Silicon runs, one at a time under `lane-b.slot`. No process of mine is left.
