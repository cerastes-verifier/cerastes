# test-mutator-c report 2: the owed twins

Outcome: the two rows that had no killer are killed. No mutant showed a missing check.

New files under tests/memory (both modes; frozen/c6 from c6-wt: every one passes; `--check-headers` on W 12547 of 12547) [R]:

| file | expect | kills |
|---|---|---|
| fnptr_tab_scope.c | verified, native-ok | positive |
| negative/fnptr_tab_scope_ended.c | permission L28 | exhale-dropped V105 (scope-exit exhale of the value field) |
| fnptr_tab_struct_copy.c | verified, native-ok | positive |
| negative/fnptr_tab_struct_copy_unset.c | uninitialized L30 | assert-dropped V123 (copy: source initialized) |
| negative/fnptr_tab_struct_copy_given.c | permission L37 | no single row (see below); kept as the only must-fail of a copy after an element was given away |

The first run failed `fnptr_tab_struct_copy_unset.c` on my own fault (warning: `dec` unused); fixed by calling it in the return, no expect line moved after a run.

## Rows left without a single-row killer, with the reasons (accepted by the orchestrator for the first two)
- Permission rows of a range: the value row and the flag row are the same test, and the callee's trusted `requires` states both again; dropping one changes no verdict [I]. Their other mutants make the row stronger. `fnptr_tab_range_reads_short.c` fails on the bounds row, not on these [R].
- `const` table values and flags in a function's `ensures`: the caller keeps half of the permission across the call, so they are framed [I]. A wrong value there is killed [R].
- Permission rows at a copy of a table (V149 to V154 of the given twin; V124, V125 destination): the same shape as the first: with V150 to V152 all dropped the trusted `requires` of `copy_arr_fn_*` still refuses [R: which2.py]. Delete `fnptr_tab_struct_copy_given.c` if only killing twins are wanted.
- Flag field's scope-exit exhale alone: the value field's exhale already refuses the read [I].

No process of mine left.
