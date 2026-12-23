# il-analyst-f report 2 (M4.7 session 5): Audit N should-fix 1 and notes 2 and 3, in `$W`

**Outcome.** Done. Beside a list with an instance over `*n`, the other list now holds the same pair, the lone `owns(*n)`, or no instance; everything else is `unsupported_annotation`. No existing or accepted program's Viper changed. No decision needed.
Diff (this change only, against `$W` as I found it): `$S/il-analyst-f/b/audit-n-fix.diff`.

## Change [R]
- `encode.cpp`: after both lists are read, both holding an instance with one of them over a place, the place and predicate must agree. Reported at the `ensures`' first instance (the pre-registered `reject_other_list_{plain,place}.c` expect that: L50 and L58). Skipped when a second instance in one list was already refused (no second diagnostic for `c38`).
- `check.cpp`, `instance_rules`: the same rule over every (`requires`, `ensures`) pair of instances.
- A plain atom in the other list was refused already (the atom rule), as you expected.
- `lower.cpp`, texts only: the separation row now says "..., or `nodes(v->head)` is not held here"; an argument the program did not spell (the dispatcher) is named in words with no backquotes ("the instance of `nodes` over the pointer that the argument points to").
- `selftest_cases85.inc`: 5 rejection cases `placerej_lists_*` (other place, other predicate, plain in `ensures`, plain in `requires`, result). `internal/encoding.md` updated.

## Proof [R]
- Self-test: 5137 lowering cases, 1563 rejection cases, 0 problems. Against `$S/n1f/st`: no `.vpr` differs; 16 `.map` files of `place_instance_*` differ (the row's text).
- Existing Viper (`pred_*`, `own_list_*`, `verifast/*`): 1144 files and maps against `$S/n1f/vpr`, 0 differ or missing.
- Audit N's programs (255 files, C23 and C++20, no-Silicon hook, n1f against now): only `a43 a44 a45 c39 e04 e05 l01 l02 l07` change, all to `unsupported_annotation`; `l04` to `l06` stay accepted; the Viper of every program accepted by both is identical. `l01`, which verified, is now refused; `e05` (another predicate over the same place) too.
- The pred_place tests in `test-mutator-e/tree` (260 runs): only `reject_other_list_{plain,place}.c` change, and they give their expected lines.
- Silicon on `b12 b22 b23 d11 e20 g11 h04` (C23): the texts read as above (`b22`, `b23` run again after I shortened the text).
- `format.sh --check`: 152 files conform.
- Not run: the lint, the mutation lane, `check.sh`; the `place_instance_*` cases under Silicon again (their Viper is unchanged).

## Report 3: a getter over a plain parameter beside a place instance (c40)
Done. `application` (encode.cpp) and `apply` (check.cpp) refuse a getter argument that is not the place, in a clause list with a place instance, and under `cerastes_old_value` and in a `decreases` where the `requires` holds one; the encoder's text names `g(*n)`. The mirror (`g(*n)` beside a plain instance) was refused already (case `placerej_place_getter_beside_plain`). Diff: `$S/il-analyst-f/c/getter-fix.diff`.
- 4 rejection cases (`placerej_getter_beside_place`, `_old_value_getter_beside_place`, `_measure_getter_beside_place`, `_place_getter_beside_plain`); check.cpp refuses the measure by its own older rule first. Self-test: 1567 rejection cases, 0 problems; `st` identical to `$S/n2f/st`.
- `$S/n2f/vpr` `pred_*`, `own_list_*`, `verifast/*`: 0 differ. Audit N's programs (C23, C++20) against frozen n2f: only `c40` changes (now refused at its `requires`); the test-mutator tree's pred_place files: no change. `format.sh --check` passes.
- Noted, not changed: a getter over a plain parameter in the lone (instance-free) list of such a function stays as for any contract without the instance: the getter's guard is `false` and the `__wf` row "calls `g(a)` without holding" reports it (probes `il-analyst-f/c/probe/p1` to `p3`, run under Silicon: `permission`).
