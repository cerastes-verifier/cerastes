# edg-backend report 2 (session 1: Part K, the encoder; briefing 2 points 4 and 1)

Base `104d615009` + the implementers' uncommitted tree. No commit, no index change. Points 2 and 3 (snapshot, V-0,
audit worktrees) are NOT done: they wait for the orchestrator's word.

## A. Point 1: the encoder's walkers through `vir::bound_read` (`src/backend/encode.cpp` only)

- `forall_index_form` (the private copy) removed; `bound_index_form` calls `vir::bound_index_form`.
- `forall_classes_in`, `forall_class_order`, `forall_widened_read` read a class read through `vir::bound_read`
  (`Kind::Class`); the key stays (argument, c), the leaf path is not looked at (two leaves are one class).
  `forall_multi_class_why`, `forall_later_class_arithmetic`: no edit (they follow).
- New `forall_unmatched_read` (a `BadIndex` or `Unmatched` read anywhere in the body).
- The counter and the walkers: in `forall_site_read`, `read_classes == 0` with a non-empty class set, or
  `read_classes > 0` with an empty class set and no unmatched read, is `lib_internal_error` at the quantifier
  (exit 3; names the function, the count and the number of classes). The class set is now computed once there.
- **Why not "counter > 0 means a non-empty set" flat:** reachable today. `a[0][i]` (`const int *const *a`) in a loop
  invariant passes the encoder with a counted read and no class, and `check.cpp` refuses it ("a read in the body of a
  quantifier that is not `p[e]` or `*p` ...", `edg-backend/probes4/cnt.txt`). A flat rule would turn that into exit 3.
- **Record 0082 item 3 says "the encoder and `check.cpp` refuse it":** for an unmatched read in a loop invariant only
  `check.cpp` does; an encoder refusal would be a new message, so none was added in Part K. For "As built".
- Not touched, though each has its own shape test: `forall_loop_body_ok` (Commit 3's) and
  `old_element_in_quantifier` (Commit 4's). Neither reads the class key (T-A).

## B. Proof of point 1 (binaries: `edg-backend/k1/bin/`, built with the others' then-current `lower.cpp`, `check.cpp`, `vir.*`)

| What | Command | Result |
|---|---|---|
| build `-Werror` | `flock build.lock cmake --build W/build/cmake -j 12` | rc 0, no warning |
| format | `scripts/format.sh --check` | 175 files conform |
| self-test | `memrun edg-backend/k1/bin/cerastes-vir-selftest edg-backend/k1/st`; `tools/cmpreg.py base/st k1/st` | 5615 lowering, 1792 rejection, 0 problems; 11230 vs 11230, differ 0 |
| subset regeneration | `flock regen.lock ... regen_vpr.py -j 4 --only <564 tests>` (list `k1/quant-tests.list`: every base `.vpr` with `forall q<n>`) | 1062 of 1062 written, 68 s; 1062 `.vpr` and 1062 maps identical to `base/vpr` |
| probes, base against new | `probes4/*.c` (138) and `probes4b/*.c` (52), both in C23 and C++20, `silicon_timeout` | messages, Viper and maps identical |

Not run: the full regeneration and the rejections over the tests (V-0, later, as ordered); no test runner; no Silicon.

## C. Point 4: the two encoder-only probes (frozen base; `edg-backend/probes4/`, `gen.py`, `run.sh`; `c23.txt`,
`c23-one.txt`, `cpp.txt`; C23 and C++20 agree)

### C1. An address of an element, or `p + i`, as a value in the quantifier's function: refused everywhere probed
| Form | `requires` | loop invariant, `check` |
|---|---|---|
| `&a[i]`, `a[i] == &b[i]`, `&a[i] != c` | `unsupported_expression`: "the address of an element, `&p[e]`, in a `pure` function's body or in the function of a quantifier (M8, decision 0065 item 1)" | `unsupported_annotation`: "... has the address of an element used as a value (M8, decision 0061 question 259)"; in a `check` of pointer elements "an element of pointer type read in a `check`" comes first |
| `c + i`, `b + 1`, `&a[i] + 1` | `unsupported_expression`: "pointer arithmetic, `p + i` in ... (M8, decision 0065 item 1)" | the same |
| `&b[i] != NULL`, `b + i != NULL` | `array_address_null_test` (no M8 text) | the same |
So record item 1 holds today; only the null comparisons carry another tag. (`*&a[i]` is refused in a contract and is
read as `a[i]` in a loop invariant and a `check`.) `&p[i].x` cannot be probed: a structure pointer parameter is refused.

### C2. The front end folds neither `false && a[i]` nor `(i < n && false) && a[i]`: every form is ENCODED and the
literal `false` is in the Viper (`falses-c23.txt`; `requires`, loop invariant, `check`; also `!(0 <= i && i < n &&
false) || a[i]`, `a[i] && false`, under the guard form). `0 && a[i]` is written `(0 != 0) && ...` (no word `false`).
- In a `requires` the `f__wf` row, and in a `check` every row, holds `... && false) ==>` in the antecedent of a user
  quantifier outside an `invariant` line: item 11's literal-`false` rule will refuse such a program's Viper. The limit
  item 11 names is real.
- For the lint: emitted Viper also holds `? loc(...).v_bool : false` (a guarded `bool` read, also in controls): the
  word `false` in a ternary arm, not an `&&` conjunct.
