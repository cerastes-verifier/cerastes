# il-analyst-C2, briefing 2 (Part A: the code)

Read `$S/briefings/common.md`; **record 0086** (`$W/internal/decisions/0086-*.md`, items 1 to 5: it wins over the plan); `$S/il-analyst-C-report-1.md`, `-2.md` and `$S/il-analyst-C-state.md`
(your predecessor's table T-A, its programs in `$S/t-a/`). Role `il-analyst-C2`, state `$S/il-analyst-C2-state.md`, report `$S/il-analyst-C2-report-1.md`.
You hold `src/vir/lower.cpp` in the main worktree (S19's column of §2's table only: `min_perm`, `call_atoms`, `struct_pointer_rows`, the call 24765 to 25055 and what a result's temporary needs
there) and the new `src/viper/selftest_cases119.inc` (`git add -N`; its line in the include list of `selftest.cpp`).

**Build, in this order, each building and passing the self-test before the next:** item 1 (every cell site's amount is bound: near 24227); item 2 (each step of a chain of two cells or more bound: 24106,
24180 to 24220; `min_perm` itself stays for one cell); item 5 (24516 to 24528); item 3 (cap by `amt_j`, last step on `m` before the division); item 4 (a map from a pointer local to the output temporaries of the calls that gave
it its value, filled where 25052 makes them; the guarded term; the single-initialiser chain). The names of the new locals: keep `amt__<n>` for amounts and take one flat prefix for the steps; tell lint-owner both in a file
`$S/part-a-shapes.md`, with one example line of every new form, **as soon as item 1 and 2 print** (it writes the lint against that file).
**Watch:** a binding under a guard or inside an expression that is evaluated conditionally (`c && f(p)`, a `?:` arm, two calls in one full expression, a call in a loop's condition or measure): the assignment must stand where the
expression would have been evaluated, once per evaluation, after the statement that changes what it reads; an assignment written when a self-test option drops rows; the position map's row for the assignment (category `internal`, as `bind` does today).
**Self-tests** in `selftest_cases119.inc`: per item one program that must verify and one that must fail for one reason; the two order traps of T-A (R1, R2) among them.
**Style:** `scripts/format.sh`; Allman, no comment on a line with a brace; comments name record 0086 and the item. No other edit in `lower.cpp`, no clean-up.

Hand back when the five items stand, the self-test passes and the entries' programs (`$S/t-a/p/`) verify through the built tool, twins failing; with: a list of what each item changes in the text (for edg-backend's inverse
tool `unname.py`), the counts from a regeneration at 8 jobs (`scripts/regen_vpr.py`, no Silicon) compared with `$S/base/vpr` by item, any file that changes outside the record's list (a STOP), and what you did not run.
