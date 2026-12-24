# test-mutator-b, report 2: the line of `pred_addr_two_alias.c`, and Step 3 (Part T's drafts and their runs)

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`. Nothing is installed in `$W/tests`. [R] = read or run this session, [I] = inferred.

## Outcome
- `pred_addr_two_alias.c`: the `expect:` line is byte for byte `error permission @ L101` again; a 28-line comment above the program shows what was removed and why (114 s). It and its twin: 12 passed, 0 failed [R: `$S/test-mutator-b/a_run3.log`]. Draft: `$S/test-mutator/slow/tests/memory/negative/`.
- Part T: **18 files, all pass on `frozen/t1` in both modes**, each in its present bytes [R: `t_run.log`, `t_run2.log`, `t_run3.log`]. Headers 12981 of 12981 ok in a copy of `t1-wt` with them; the 3 positives compile with gcc and clang `-Wall -Wextra -Werror`.
- **A defect that my first draft met (fails closed, exit 3, "cerastes bug")**: a `static int` local in an implementer, beside a LOCAL table of function pointers lent through the type, gives "Silicon's own check of the precondition of `run_fn` ... insufficient permission to access lvloc(block_of(loc(GB_counted__n__0(), 0))).lv" at the call. A correct program is not verified. Audit T item 4 describes it and finds it older than Part T (`i2`, `i3` on `frozen/a1`); his trigger is "cells of another type than the static". Reproducer: `$S/test-mutator-b/T.v1/tests/memory/fnptr_tab_param_static.c` [R: both modes]. My draft now uses a file-scope `const` table, which verifies; no test pins the defect. It wants a row in the handoff or a fix: your call.

## Part T, files (`$S/test-mutator/T/tests/memory/`)
| file | expect | first run | pins |
|---|---|---|---|
| `fnptr_tab_param.c` | verified | passed | `K2 **` and `K2 *const *`, range atom, guard, quantifier, a write under `owns_range`, an element type with a contract |
| `negative/fnptr_tab_param_index.c` | precondition @ L73 | passed | index past the table |
| `negative/fnptr_tab_param_hole.c` | precondition @ L73 | passed | a null element breaks the quantifier |
| `negative/fnptr_tab_param_forgets.c` | check @ L76 | passed | only the type's `ensures` is known after an owning call |
| `negative/fnptr_tab_param_element_requires.c` | precondition @ L66 | passed | the element type's `requires` at `t[0](x)` |
| `negative/fnptr_tab_param_reads_write.c` | function-type:permission @ L74 | passed | `reads` given, `owns` needed |
| `negative/fnptr_tab_param_promise.c` | function-type:postcondition @ L74 | unused `dec` warned | the type promises a non-null element |
| `negative/fnptr_tab_param_no_atom.c` | **lifetime** @ L28 | predicted permission | no atom over the table: the read is refused |
| `fnptr_tab_param_static.c` | verified | the defect above | a `static` local reached through the table |
| `negative/fnptr_tab_param_static_value.c` | check @ L42 | the defect above | its value is the `ensures`'s and no more |
| `negative/fnptr_tab_reject_recursion_implementer.c` | recursion @ L27 | predicted L35 | an implementer that calls `t[0]` |
| `negative/fnptr_tab_reject_recursion_const.c` | recursion @ L27 | passed | by what a type grants of a `const` table |
| `negative/fnptr_tab_reject_recursion_onward.c` | recursion @ L43 | passed | through two tables |
| `negative/fnptr_tab_param_reject_depth.c` | unsupported_type @ L17, L20 | predicted the typedefs' lines | `K2 *` and `K2 ***`, reported where the type is used |
| `negative/fnptr_tab_param_reject_other_type.c` | unsupported_expression @ L28 | unused functions warned | a table of another element type |
| `negative/fnptr_tab_reject_grant_type.c` (flip) | function_pointer_recursion @ L34 | passed | header rewritten; the program is the same, the `// <- here` comment moved from L16 to L34 |
| `fnptr_kconst_fn_type_param.c` (flip) | verified | passed | the retired pin's form, now called with its `const` table |
| `negative/fnptr_kconst_fn_type_param_null.c` | null-dereference @ L33 | passed | its twin |

`T/DELETE.txt`: `tests/memory/negative/fnptr_kconst_reject_fn_type_param.c` (its form is the positive above).

## For you
1. **The advisor's premise** said `permission` at the read with no atom; the program says `lifetime` ("uses `t` after the object it points to may have ended") [R]. The read is refused either way. I took what the program does; say if the record must name the category.
2. Not pinned from Audit T's list: a `K2`-mismatch through a member store (`t4`), a redeclared parameter (`w17`), `owns` over `const` cells (`k1b`), `K2 *const *const *`, a table of length 2 passed short. Say if you want them.
3. None of the headers says "pre-registered": Part T's code stood before the drafts.

Generators: `$S/test-mutator-b/gen_t.py` (first-run drafts kept in `T.v1/`). `$S/t1-wt/tests/` holds these drafts (copied, as briefed; the flipped file deleted there). No process of mine is running. Not run: lint over these files, mutation lane, `check.sh`.

Next on resume: Step 4 (Part L), the two pins on `frozen/a2`, Step 2 (mutation lane).
