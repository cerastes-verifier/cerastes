# test-mutator, report 2: question 821 (`S821`), the advisor's forms and table A0

Outcome: the drafts are written; nothing is installed and nothing ran. `S`, `S821` and `A` together pass `run_tests.py --check-headers` in a copy of the tree (12965 of 12965) [R: `tools/overlay_check.sh S S821 A`]; the new and changed positives compile with gcc and clang `-Wall -Wextra -Werror` [R]. Every prediction below is unrun. Install: `tools/install.sh S`, `S821`, `A` (copy, then delete the files of the part's `DELETE.txt` in the tree without staging; `S` also moves the `twin:` lines).

- **`static_local_ext_same_type_leaf.c` did have two leaf types** (`int` and `long`): changed to two `long` leaves, with its twin and `..._other_type_no_part.c`, which is derived from it.
- **S821:** 2 flips, 2 deleted twins, 3 new refusals. No `twin:` line outside the deleted files names a flipped file [R: grep]. No new positive: `static_local_ext_nested_leaf.c` with `..._nested_leaf_checked.c` already pins nested structures whose leaves all have the output's type [R].
- **Own initializer:** I predict the existing rejection `unsupported_declaration` ("used in its own initializer") at the declaration, as any declaration that reads its own variable; "written with the local by hand" does not compile, so there is no other program to take the error from [I].
- **A0 refused forms with no pin of mine:** `_Generic`, `({ ... })`, a compound literal, `sizeof` of a variable array, a `volatile` read (refused at the declaration already), an `owning` or marked member at depth (`own_tree_reject_holder_deep.c` pins the link). Say if you want the first four.
- **Least sure:** the tag of the GNU `?:` file (the front end may refuse it in its own words in C++20), the aggregate and marked-variable lines of `pred_arg_reject_forms.c`, `pred_arg_member_freed` (`lifetime`), the line of `pred_arg_pointer_leak`.
- `tests/README.md` is modified in the worktree and not by me (the self-test text of Part K) [R: `git status`; I wrote nothing under `W/tests`].

| part | file (under `$S/test-mutator/<part>/tests/`) | prediction | note |
|---|---|---|---|
| S821 | `memory/static_local_ext_leaf_kinds.c` | rejected unsupported_declaration @ L32 | flip |
| S821 | `memory/static_local_ext_leaf_kinds_enum.c` | rejected unsupported_declaration @ L28 | flip |
| S821 | `memory/negative/static_local_ext_leaf_other_leaf_void.c` | rejected unsupported_declaration @ L21 | the wrong program of orch/q1 |
| S821 | `memory/negative/static_local_ext_leaf_nested_mixed.c` | rejected unsupported_declaration @ L27 | nested mixed structure |
| S821 | `memory/negative/static_local_ext_leaf_pointer_int.c` | rejected unsupported_declaration @ L21 | pointer and int beside `int *` |
| S | `memory/static_local_ext_same_type_leaf.c` | verified | CHANGED: leaves now `long`, `long` |
| S | `memory/negative/static_local_ext_same_type_leaf_value.c` | error check @ L31 | CHANGED with it |
| S | `memory/negative/static_local_ext_other_type_no_part.c` | rejected unsupported_declaration @ L21 | CHANGED with it |
| S | `memory/negative/static_local_ext_other_type_result_member.c` | rejected unsupported_declaration @ L21 | S0 row `owns(r->x)` |
| S | `memory/negative/static_local_ext_other_type_result_behind.c` | rejected unsupported_declaration @ L20 | S0 row `owns(*r->p)` |
| A | `memory/pred_arg_arithmetic.c` | verified | CHANGED: bitwise and shift operators added |
| A | `memory/negative/pred_arg_arithmetic_shift.c` | error shift @ L57 | shift check at the argument |
| A | `memory/pred_arg_operators.c` | verified | CHANGED: pointer to bool added |
| A | `memory/pred_arg_push_address.c` | verified | CHANGED: `push(&other, other == NULL)` |
| A | `memory/negative/pred_arg_push_address_bool.c` | error check @ L83 | its twin |
| A | `memory/pred_arg_statement_position.c` | verified | unbraced `if`/`else`, `case`, label |
| A | `memory/negative/pred_arg_statement_position_if.c` | error null-dereference @ L69 |  |
| A | `memory/negative/pred_arg_statement_position_arm.c` | error null-dereference @ L72 |  |
| A | `memory/negative/pred_arg_statement_position_case.c` | error null-dereference @ L82 |  |
| A | `memory/negative/pred_arg_statement_position_label.c` | error check @ L90 |  |
| A | `memory/negative/pred_arg_own_initializer.c` | rejected unsupported_declaration @ L79; rejected unsupported_declaration @ L87 | `x = f(l, x->next)`, `int k = g(c, k + 1)` |
| A | `memory/negative/pred_arg_global_not_owned.c` | error permission @ L57 | the old L81 |
| A | `memory/negative/pred_arg_reject_forms.c` | rejected unsupported_expression @ L94, L102, L110, L118, L126, L133, L140, L148, L158, L167, L176, L184, L193, L202 | CHANGED: pointer arithmetic, `*(p+1)`, decay, pointer cast added |
| A | `memory/negative/pred_arg_reject_gnu_conditional.c` | rejected unsupported_expression @ L57 | GNU `x ?: y` |
