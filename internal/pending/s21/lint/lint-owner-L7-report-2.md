# lint-owner-L7: both points of Audit L taken; r4 lints clean

(1) `stated_offset_zero` in the auditor's form; token clause in `StatedExemptionTests`, his breaks refused; mutant class `ar-stated-token`.
(2) `_carried_read` needs the layer of `A`'s own member. STRICTER than his form: in the same CHAIN of places, not on the same line (new `_chain_layers`; a `||` row: same line). His form passes an invariant whose antecedent keeps the own layer while the asserted token reads through the other one; a test has it. No mutant class for (2). His `second.c` break is tested on the fixture, not on that file.

| check (final lint) | result |
|---|---|
| S/r4/vpr | 20151 clean |
| S/r4/st; r3 self-test files; base emissions | 6254; 6252; 99: clean |
| F5 corpus, 332 files | 128 findings, all the six known programs (64 by r2, 64 by f5a) |
| `ar-` sweep, r4's 41 row files | 767, 0 survivors |
| `ar-` sweep, older files, suffixed copies | 0 survivors (old text: 40 `ar-kind`, as in report 1) |
| `cg-` sweep, 145 files | 4319, 0 survivors |
| ablation of the new conditions | each fails a test |
| test_lint_viper / test_lint_mutate, selected classes | 208 / 48 OK |

internal/notes/s9.md: section "Added by S21 session 2" added at the end.
Also in `forperm_exemption_problem`: passes the disjunct.
Not run: whole suites, run_selftests.py, any verifier. Counsel: none.
