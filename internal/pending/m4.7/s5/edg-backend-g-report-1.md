# edg-backend-g report 1: Audit X2 should-fix 1

**Fixed in `$S/x1-wt`, uncommitted** (`src/backend/encode.cpp` only). Diff: `$S/edg-backend-g/fix.diff`. [R]

- `CellTempScope` now stands ahead of the temporaries in `fold_statement` and `return_statement`. `expression_statement` was already right. The two helpers that make temporaries have no other caller that declares nothing of the program's own.
- His six probes (C23 and C++20, Silicon): five verify; `j_label_assign.c` fails `check@L123`, which its contract predicts (`drop_first` promises only a count no larger than before).
- Wrapped returns at body ends (`$S/edg-backend-g/src/p_*.c`, both modes): last statement, if/else, switch in do-while verify; `missing-return`, `leak` (return and closing brace) and a `check(1 == 0)` after a label all report.
- `edg-backend-f`'s programs: hook output, exit status and `.vpr` identical to the pre-fix binary, 166 program/mode pairs (hook, not Silicon).
- `pred_*`, `own_list_*`, `goto*`, `switch*`, `loop*` (tests and doc): 1734 files written; identical to the pre-fix binary (all) and to `n2f/vpr` (2996 files with `.map`; 472 not in `n2f`).
- Self-test: 5144 lowering, 1571 rejection, 0 problems; against `n2f/st` only the 14 `local_instance_*` files are new. Format: 153 conform.
- Not run: `run_tests.py`, `lint_viper.py`, `check.sh`; no test written under `tests/` (the audit's goto-over-fold pin is still owed).

**Cast text (`push((struct node **)&head, 2)`): left.** Naming the cast needs a new record from the scan to the refusal, more than one line.

**Remaining, not changed:** for a declaration (`T *y = drop_first(head);`) the temporaries are not wrapped (they precede the program's own `y`). A `goto` over it is rightly refused, but in C23 the text names `head` instead of `y` (`p_goto_over_decl.c`; C++ gives EDG error 546).

`x1-wt/build/cerastes`, `cerastes-fe`, `cerastes-vir-selftest` are now real files (the links into `frozen/` were replaced; `frozen/` untouched). No process of mine is left; no advisor, no agents.
