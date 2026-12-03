# edg-backend report 3 (the two reads before Part A's encoder half), 2026-12-02, ~17:25 UTC

Read at b9a35f5c (`src/` as at d3438ec6). Probes: the frozen-equivalent binary of lane `edg` (md5 of `build/cerastes` equal to
`build/e2-frozen/cerastes`), both modes (`--std=c23` and `--std=c++20`), files in the lane's `build/e2-probe-1b/` (ignored by git).
Nothing in `src/` was touched. "Rejected" below is the first diagnostic printed.

## Read 1: what today's encoder does with the folded forms

How a folded constant is read (code, `constant_value`, E 8537-8700): a `ck_integer` constant that records its original expression
(`c->expr` or `local_expr_ref`) is encoded FROM that expression, with `const_depth` raised by one (E 8695-8700); a constant that
records none and has an `orig_type` is rejected ("a folded constant whose original expression is not recorded"); only a constant with
no `expr`, no `local_expr_ref` and no `orig_type` is taken as the plain literal (`literal(c, t, pos)`, E 8742). A `ck_address`
constant of kind `abk_variable` goes to `address_constant` (E 10073): its original expression is encoded with `const_depth` and
`addr_const` BOTH raised by one (so `const_depth == addr_const`), its absence reads the target directly.

Runs (every file has one function in a one-statement body; "C" = c23, "C++" = c++20; the output is the same in both modes unless said):

| # | file | program | outcome today | rejected by |
|---|---|---|---|---|
| 1 | f1 | `int ga[4]; int f(void){ return &ga[1] < &ga[2]; }` | rejected, both modes | `address_of` in a folded context ("taking an address in a contract, an invariant or a measure, or in an expression the compiler folded to a constant"): the original expression is encoded and its operand `&ga[1]` stops it, **before** `comparison()` reaches its own ordering rejection |
| 2 | f2 | `long f(void){ return &ga[3] - ga; }` | rejected, both modes | `operation()`'s default: "a difference of pointers, `p - q` (M4.5e2, decision 0059 item 1)" (the `-` is the first node met) |
| 3 | f3 | `struct S{int x; int y;}; struct S gs; int f(void){ return &gs.x < &gs.y; }` | rejected, both modes | `address_of` in a folded context, as 1 |
| 4 | f4, f5 | `int *f(void){ return ga + 2; }` and `int *q = ga + 2; return q != 0;` | rejected, both modes | `operation()`'s default for `padd`: the `ck_address` constant's original expression is encoded (`const_depth == addr_const == 1`) and the `+` is the first node |

More contexts of the same folds, same files (g1-g6, h1-h3 in the lane): a global initializer `long gl = &ga[3] - ga;` (C: "in C, an
initializer that names another object", C++: the pdiff default), `int gb = &ga[1] < &ga[2];` and `&gs.x < &gs.y` as a global
initializer (C: the same "names another object"; C++: `address_of` folded context), `int *gp = ga + 2;` (both: `address_target`,
"an address into the array `ga` that is not exactly its decay: M4.5e2 ... items 1 and 9", unsupported_declaration), `static_assert(&ga[1] < &ga[2], ...)`
(C: front end error #60; C++: `address_of` folded context), `int b[&ga[3] - ga] = {0};` and `case &ga[3] - ga:` (both modes: the pdiff default),
`static int k = &ga[1] < &ga[2];` (C "names another object"; C++ `address_of` folded context).

**No fold of the four verifies today as a plain constant.** Every one of them is encoded from its original expression and rejected.
So no change of an existing verified outcome is at stake, and nothing here is the owner's question. Two consequences for Part A:
- Rows 1 and 3 and their global-initializer forms are stopped by `address_of`, which Part A does not change (it still rejects in
  `const_depth > addr_const`): they stay rejected whatever `comparison()` does, with today's text.
- Rows 2 and 4 and `case`/array-bound forms are stopped only by `operation()`'s default. If the gate were `const_depth <= addr_const`,
  row 4 (`return ga + 2;`, `int *q = ga + 2;`, an address constant, `const_depth == addr_const`) would be accepted from Part A
  (built as `ElemAddr(GlobalAddr ga, 2)`, exactly as `&ga[2]` is read there today); and so would `&ga[3] - ga` as `PtrDiff`
  if `address_of` did not stop it first (it does not stop `&ga[3] - ga` in rows where the `address_of` sits inside the
  `const_depth == addr_const` read; today row 2 is rejected at the `-`, before any operand). **The record says each folded form keeps today's
  behaviour until its rule is written, so I will build the gate as `cx_.const_depth == 0`** (not `<= addr_const`): every folded form
  keeps today's rejection and text, `ga + 2` in code stays rejected in Part A, and the rule that accepts it is a one-line widening of the
  predicate when the record gives one. If the orchestrator wants `ga + 2` accepted in Part A (it is `&ga[2]`'s twin), say so and
  I widen it to `const_depth <= addr_const` (then `&ga[3] - ga` is still rejected where its `address_of` is read in const_depth > addr_const,
  but a `PtrDiff` of a folded address constant over `GlobalAddr`s would be accepted; that needs its own case first).

## Read 2: `same_pure_expr` (the encoder's, E 27471-27558; `vir::same_pure_expr` at E 6275, 15793 is another function)

Callers, by name and line:
1. **`detect_self_comparison`** (E 27590; the call at E 27608), called from `comparison()` at E 12539 for every comparison kind (`==`, `!=`,
   `<`, `<=`, `>`, `>=`), in code (`written_outside_macros(e)`) and in annotations (always). This is the self_comparison rule
   (`Diag::self_comparison`). It first peels generated conversions of both operands; an operand that is a constant goes to
   `same_named_constant`; otherwise `same_pure_expr(l, r, &has_object)` and `has_object` (a variable or parameter occurs).
2. **`detect_overlapping_comparisons`** (E 28147; call at E 28160; itself called from `logical()` E 12643). `var_compare` (E 28083) accepts
   only a comparison whose operand `v` is a bare `enk_variable` or `enk_param_ref` against a literal, so `a.var` and `b.var` are
   always bare variables: **a padd, psubtract, pdiff or ordering node can never reach `same_pure_expr` through this caller**.
3. The recursion inside `same_pure_expr` (E 27549) over the operands of a listed operation kind.

The case list (E 27500-27530) already has `eok_lt`, `le`, `gt`, `ge`, `eq`, `ne`, `eok_array_to_pointer` and `eok_subscript`; it has no
`eok_padd`, `eok_psubtract`, `eok_pdiff` and no `eok_address_of`. What a "same" for the three kinds would do:
- `p + 1 == p + 1`, `a + 1 == a + 1`, `p - 1 < p - 1`, `(p - q) == (p - q)`, `p + i == p + i` (same operand order, same variables, equal constants)
  become `self_comparison` where today they are silent (today `padd` is refused before the comparison is built; so today they are
  `unsupported_expression`, not silent). `p < p`, `p == p`, `x == x` are same today and unchanged.
- It changes **only** caller 1's decision for those shapes; caller 2 is unreachable; no other rule reads it.
- Operand order matters: `p + 1` against `1 + p` is not "same" (the nodes differ in operand order), so it stays silent where GCC's
  `operand_equal_p` might fold the commutation; `&a[1] + 1` is never "same" (`address_of` is not in the list: a barrier, as `&a[1] == &a[1]`
  is today); conservative, not unsound: the rule is a parity warning, not a verification rule.
- Gating: the new cases are added only when the Part A flag is open (otherwise in annotations, where `padd` is refused with
  `unsupported_expression`, `p + 1 == p + 1` would turn into `self_comparison` with the flag closed: a changed tag for a rejected program;
  the flag keeps "gate closed: nothing"). With the flag open, an annotation's `p + 1 == p + 1` is `self_comparison` (as `x == x` is in an
  annotation); that is a rejection either way.
Nothing else reads the function; no existing test uses a `padd`, `psubtract` or `pdiff` (they are all rejected today), so no existing outcome can change.
