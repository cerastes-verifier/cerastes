# test-mutator-6, report 2 (S19 session 1)

**Outcome: each of the five kinds has its answer. `none < amt` has killing tests in the tree (a). The other four have none: they are true by construction of the amount (b), and each still fails alone, on some verified test, when the amount is made wrong. No finding about a wrong program. A gap to know: if the lowering stopped writing a `>= amt` row or a sum row, no lint rule and no test would notice. Nothing changed in `tests/`, `scripts/`, `src/`; nothing committed; no counsel call.**

## The run (report 1's, ended 10:51Z, 26 of 26)
- Rows that read a named amount: 94 mutants, all survivors, ten groups.
- Other rows (point 3, not chased; the separation rows are among them): 688 mutants, 35 killed, 653 survivors. By class (killed/survivor): `assert-dropped` 10/395, `bound-widened` 19/168, `guard-true` 4/32, `conjunct-dropped` 0/30, `exhale-dropped` 0/20, `amount-raised` 2/8.

## By kind
`S` = `build/s19/s1`; `V<n>` = line of the test's C23 `.vpr`.

| kind (mutants) | (a) a test of the tree that fails at the row | (b) why none fails | a wrong amount makes exactly this row fail | notices a missing row |
|---|---|---|---|---|
| `none < amt` (26) | **yes, 21 tests**: see below | not true by construction: nothing held gives `none` | (a) stands for it | `amt__N`: lint (`lint_viper.py:4309`) and the tests. `t__N` (range): the tests only, the lint passes |
| `amt < write` (26) | none | `amt = m / k`, `k >= 2`, `m` a held permission, so `amt <= write/2` | every divisor made 1: `doc/modules/ROOT/examples/memory/array_element_pointer.c` V137, 1 error | `amt__N`: lint, same rule. `t__N`: nothing |
| `perm(cell, flag, value) >= amt` (16) | none | `amt = min(.., perm(that leaf), ..) / k` | every amount made `write / k`: `tests/memory/heldgroup_lend_control_reads_cell_int_lit.c` V125, 1 error | nothing |
| `perm(lvloc) >= amt` (14) | none | `amt = min(.., perm(lvloc), caps) / k`; caps only lower | `write / k`: `tests/memory/const_stat_scalar_lend_live.c` V112, 1 error. Minimum turned to maximum: `tests/memory/trusted_ptr_cmp_stated_global.c` V60, 1 error | nothing |
| sum rows (12) | none | at most `n` atoms on one block, each amount `<= perm / (n+1)`, so the sum is below `perm` | `write / k`: `tests/memory/static_local_ext_written_atoms.c` V114, 1 error | nothing |

**How (a) was searched.** Every must-fail test whose Viper in `S/a2/vpr` has such a row at an expected line with the expected category (318; `S/tm6/r2/cands.tsv`) was run unmutated, C23 (C++20 where no C23), and each reported Viper line was compared with those rows. All 318 ran. Only `none < ..` rows are ever reported: 25 errors in 21 tests (`S/tm6/r2/hits.tsv`). The 26 new tests are covered by the mutation run itself.

**(a) shown by taking the row out** (all 21 are in `tests/memory/negative/`):
- `const_ptr_init_lend_other_block.c`, V286 `assert none < amt__1` out: the `permission` at L38 is gone; the call reports its own precondition (V292, `internal`).
- `range_call_reads_after_keep_gone.c`, V213 `assert none < t__4` out: the `permission` at L38 is gone; V217 reports `uninitialized` there.
- The others: `const_ptr_init_lend_empty_range.c`, `const_ptr_init_lend_holder.c`, the `range_least_*_gone.c` and `struct_array_copy_after_keep*_gone.c` families (`hits.tsv`).

**The reasons of (b), checked.**
- Divisors: all 14,386 amount assignments of `S/a2/vpr` divide by 2 to 6, none by 1. The lint refuses a divisor below 2 for `amt__N`.
- `< write` is the one row Silicon can fail to prove in a right program: report 1's hand edit that removed the output caps gave `amt__1 < write might not hold` (a sum over chunks that may alias). That is a false alarm, not a proof of a wrong program.
- With a row dropped, a failing state still ends in an error: the call's precondition is exhaled, never assumed. The rows give the category and the message.

**The hand edits, in numbers** (`S/tm6/r2/edit.py`; lane runs `tm6-edit`, `tm6-edit2`; an edit changes every amount of the file):
- Divisor made 1: `amt < write` fails, and nothing else, on 95 of 114 verified tests in one run and 96 of 149 in the other.
- `write / k`, on 60 verified tests with cell rows: 2 fail at a cell row alone, 2 at a liveness row alone, 1 at a sum row alone; 33 still verify; the rest fail at more than one place.
- Minimum turned to maximum (cap steps left): 34 of 35 verified tests still verify. The rows rarely see a wrong minimum, because `k >= 2` leaves room and the operands are often equal. The exhale at the call still checks whatever amount is passed.

**"Notices a missing row".** One row taken out of an emitted file, with its map entry, then `lint_viper.py` run on it (`S/tm6/r2/lintmk.py`; six positive tests). Only the `amt__N` bound rows are reported ("the amount `amt__1` has its two bound rows", record 0086 item 11). I found no self-test in `src/viper/selftest*` that pins a call's `>= amt` or sum row. The only other guard is the text comparison of a regeneration.

## Older runs
The base writes these rows over the written-out amount, and older runs listed them unkilled:
- `internal/pending/m4.7/s2/test-mutator-e-report-1.md` (V199, V200, V203, V204, "the lent amount's rows": `< write` and both sum rows are arithmetic consequences).
- `internal/pending/m4.7/s2/mutate-owed-part-x.md` ("the rows give the category and the message, they do not carry the proof") and `-part-a.md` (`none < t__N`).
- `internal/pending/m4.7/s3/mutate-owed.md` (`none < t__4`, `t__4 < write`).
- `internal/pending/m4.7/s4/owed-pg.md` (sum rows over `amt_0`).
- `internal/pending/m4.7/s7/test-mutator-c-report-4.md` ("the automatic amount rows of the parameter cell").

So the families are not new with Part A; the names `amt__N` in them are.

## Open
- The orchestrator's call: whether the missing guard for the `>= amt` and sum rows (and the range bound `t__N < write`) is worth a lint rule now or a line for M4.8. It fails closed: a lost row costs a category, never a proof.
- Scratch left on clang4 in our lane only: `build/s19-mut/tm6`, `build/s19-jobs/tm6-{base,edit,edit2}`.
