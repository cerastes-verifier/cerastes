# test-mutator-668 report 2 (M4.6 session 9, question 668)

Outcome: (1) done, nothing run. 2 files added (generator `$S/test-mutator-668/gen.py` extended; now 100 tests: 41 positives, 59 twins):
- `tests/memory/heldgroup_lend_reads_char_keep_beside_int.c` (Audit Q's S4, copied from `$S/audit-q-probes/q/n2_reads_char_keep_beside_int.c` with a `(void)r;` for the native check): `f(const char *p, const int *r)`, `reads(*p) && reads(*r)`, `ensures reads(*r)`, reads a literal, `keepr(p)` keeps the read share. Pre-registered: verifies in both modes (auditor [R, report q-1 S4]: verified on q0, exit 3 on the tip; its Viper mutants without the cell terms / narrowed or strict range test fail at the group's give-back row).
- `tests/memory/negative/heldgroup_lend_reads_char_keep_beside_int_vacuity.c` (twin): the same program plus `CERASTES_CHECK(false)` after `keepr(p)`: `check` at L23, one error, no internal check. This verdict is mine, pre-registered without a run of any binary (the positive's q0 result is the auditor's). It is a vacuity twin, not a keeping-callee twin of `reads(*p)` (the design's warning; the keep is the positive's point and `f` does not promise `*p` back).
Checks: `run_tests.py --check-headers` green (10926 headers ok); native clang/g++/gcc `-Wall -Wextra -Werror` green on all 100.
The 98 earlier tests kept as they are (no change). Not pinned (exit 3 per the record): owned range lent to a `reads_range` callee beside another read site of the field (q/b1, b6), a `cerastes_live` site (q/b2), a structure with an array member lent whole (q/b4).
Waiting for `$S/frozen/q/README`; then as the one runner: my 99 (now 100) tests, the `stay/` probes (10), the 47 `mc_*` self-test cases, `viper_mutate.py` on my twins.
No process of mine running.
