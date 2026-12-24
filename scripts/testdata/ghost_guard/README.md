Emitted Viper of a `check` whose getter is evaluated under a condition (record 0074 item 17): the framing row is `assert G ==> (perm(P(a)) > none)`, `G` the condition of the evaluation.  For `GuardedCheckTests`
(test_lint_viper.py) and `GuardRowClassTests` (test_lint_mutate.py).

- `shapes.vpr`: `shapes.c` of this directory (one function per shape: `||`, `&&`, both branches of `?:`, nested ones, `!`, two getters, a sum, one application twice), `verify --std=c23 --keep-vpr`.
- `getter_check_false_alarm.vpr`: the C test `pred_addr_getter_check_guard_false_alarm.c`, the same way.

The file paths in the maps are cut to `tests/` and `third_party/`.  Regenerate from the same sources when the lowering's text changes; never edit a row to make a test pass.
