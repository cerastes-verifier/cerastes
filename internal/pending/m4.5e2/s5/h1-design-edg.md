# H1, the encoder side (edg-backend-1; read only; HEAD 13720dfe)

All file:line references are `src/backend/encode.cpp` unless a path is given. Nothing was edited. The one probe run
(under the run lock) is `build/m4.5e2/s5/tmp/probe/h1.c` and `h1.cpp` (`--c23`, `--c++20`, `--il_display`; trees read
with `internal/pending/m4.5e2/s1/p86/ex.py`); its trees agree with il-inventory P86 (g) and with each other in both modes.

## 0. What H1 builds on the encoder side, in one paragraph

`allocation_view` (L22199) learns a second, separate path for ONE spelling: the call `malloc(n * sizeof(T))` (platform
`malloc`, `sh.size_params.size() == 1`), `n` a non-constant integer expression without side effects, `T` the cast's
pointee, one integer type that is not a character type. That path (a) encodes the product through `expr()` as today
(its rows are record 0022's), (b) passes the SAME encoded count node to a new counted view as its one argument, (c) builds
the counted view with its own cache key and reason text. Every other size spelling keeps today's path and today's
rejection, with the text re-pointed to M8. The one-object path and its Viper do not change (the lowering's decision, not
mine, makes `free`'s rows length-generic in a unit that holds a counted view).

## 1. The IL tree and the recognizer

### 1.1 Trees (probe, both modes identical; il-inventory P86 (g) R7, R8). `T` is `int`; `ulong` is `unsigned long`

The argument `ops[1]` of `call(routine malloc, ...)` (`operands_of(call)`: `ops[0]` is the routine; the loop at L22250
and `size_params` use `k + 1`):

| spelling (source line of the probe) | `ops[1]` |
|---|---|
| `n * sizeof(int)`, `int n` (L7) | `multiply(cast(var n{int}){ulong:g}, const[4UL]{ulong}){ulong}` |
| `u * sizeof(int)`, `unsigned u` (L8) | `multiply(cast(var u{unsigned}){ulong:g}, const[4UL])` |
| `s * sizeof(int)`, `size_t s` (L9) | `multiply(var s{size_t}, const[4UL])`: no cast at all |
| `l * sizeof(int)`, `long l` (L10) | `multiply(cast(var l{long}){ulong:g}, const[4UL])` |
| `sh * sizeof(int)`, `short sh` (L17) | `multiply(cast(var sh{short}){ulong:g}, const[4UL])`: one conversion, short to ulong |
| `(size_t)n * sizeof(int)` (L13) | `multiply(cast(var n{int}){size_t}, const[4UL])`: the cast is written (not `g`) |
| `(n + 1) * sizeof(int)` (L18) | `multiply(cast(add(var n, const[1]{int}){int:p}){ulong:g}, const[4UL])` |
| `n * sizeof *p` (L12) | the SAME tree as `n * sizeof(int)`: only the constant's original expression differs (see 1.2) |
| `sizeof(int) * n` (L11) | `multiply(const[4UL], cast(var n){ulong:g})`: operands transposed |
| `n * 4` (L15) | `cast(multiply(var n{int}, const[4]{int}){int}){size_t:g}`: a product in `int`, then a generated cast; no `sizeof` |
| `2 * sizeof(int)` (L16) | `const[8UL]{size_t}` (folded; original `multiply(2, 4)`) |
| `n * sizeof(long)` into `int *` (L19) | `multiply(cast(var n){ulong:g}, const[8UL])` |
| `calloc(n, sizeof(int))` (L20) | `call(routine calloc, cast(var n{int}){size_t:g}, const[4UL]{size_t})`: two arguments |
| `malloc(n)` | `cast(var n){size_t:g}` (or `var n` for `size_t n`) |

C++20 only adds `noexcept(true)` to the routine's type. `int *p = malloc(...)` in C (no written cast) reaches the same
node: `pointer_conversion` (L17587) is entered for any conversion node with a pointer result and a pointer operand, and
`allocation_view` is called at L17598 from there (`!cx_.contract && !cx_.annotation && cx_.const_depth == 0`).

### 1.2 The recognizer (new function `counted_size`, called from `allocation_view` right after `to` is known, L22232 (after `to`), BEFORE the loop that encodes `ops[i]`)

Accepted iff all of (every other case is refused with its own message, section 1.3):

1. `sh.size_params.size() == 1U` and `sh.zeroed == false` (malloc and `vlibc_malloc`; see question Q1 for the second);
   let `at = size_params[0] + 1`.
2. `m = ops[at]`; `m->kind == enk_operation`, `m->variant.operation.kind == eok_multiply`, `operands_of(m).size() == 2U`.
   (A folded product is `enk_constant`, so a constant count never gets here; `const int k = 4; malloc(k * sizeof(int))`
   folds to `4UL` and keeps today's path: one object when `k == 1`, rejected otherwise.)
3. The RIGHT operand `mo[1]` is `enk_constant`, `variant.constant.ptr->kind == ck_integer`, and the original expression
   `orig = expr_node_from_constant(ptr)` (L9401 does this; guard `ptr->expr != nullptr || ptr->local_expr_ref`) has
   `orig->kind == enk_sizeof` and `orig->variant.sizeof_info.is_type == TRUE` (il_def.h `sizeof_info`; this is how
   `reject_computed_sizeof_operand`, L9547, reads it). `sizeof *p` has `is_type == FALSE` and is refused (the briefing
   keeps it out). The type must match the cast's pointee: `f_identical_types(skip_typerefs(si.variant.type), pt,
   ITF_IGNORE_TOP_LEVEL_QUALIFIERS) != 0` (the helper L17580 already uses this flag set; typedefs are skipped so
   `sizeof(myint)` with `myint *` passes; `long` against `long long` is NOT identical and is refused although record
   0032 gives them one VIR type). Also `constant value == size_of_type(pt)` (defensive; read as L22260 does with
   `decimal_value`).
4. The LEFT operand `mo[0]`: `peel_generated_conversions(mo[0])` (L25339) is not `enk_constant`, and
   `first_effect(mo[0]) == nullptr` (L26882: no assignment, `++`/`--` or call anywhere in the count). This is a SOUNDNESS
   condition, not a style one: the count node is evaluated twice in the VIR (once in the product, once as the view's
   argument); an effect would run twice (or, with a call, with two results). Whatever `value_type` and `expr` accept is
   otherwise allowed: any integer type of the count (`int`, `unsigned`, `short`, `long`, `size_t`), a written `(size_t)n`,
   `n + 1`, `a * b`, `*q`, `s.n`, `p->n`. An enumeration count is refused by `conversion()` (L17720: an implicit
   conversion of an enumeration value) with the existing text; a floating count by `value_type`.
5. The pointee: `pt->kind == tk_integer`, not an enumeration (`variant.integer.enum_type`), and
   `variant.integer.int_kind` in `[ik_short .. ik_unsigned_long_long]` (il_def.h L5659 to L5675: this excludes `ik_char`,
   `ik_signed_char`, `ik_unsigned_char`, and `ik_int128`/bit-precise). `bool`/`_Bool`, `wchar_t`, `char8_t`, `char16_t`,
   `char32_t`, `float`, `double`, pointers and structures are refused (fail closed; Q4 asks about the char-like integer
   kinds, because I did not probe how EDG types `wchar_t` and `char16_t` and the implementer must, with one probe).
6. The existing checks that precede the size (L22202 to L22236: routine usable, C++ vlibc, `void *`, qualified pointee,
   `value_type` of the cast, pointer pointee) all stay first and unchanged.

### 1.3 The neighbouring spellings, each refused at the C line of the allocation call (`call->position`, as today) with `Diag::unsupported_expression`, message naming M8 (home per record item 1's amendment: "a form is built only when a consumer needs it"; `calloc`'s counted forms, structures and pointer elements keep the homes of item 1's table)

| spelling | message (text starts) | home named |
|---|---|---|
| bare variable `malloc(n)` | "an allocation whose size is a bare variable or a call: write `n * sizeof(T)`" | M8 |
| `sizeof(int) * n` | "a count written after `sizeof(T)`: write `n * sizeof(T)`" | M8 |
| `n * sizeof *p`, `n * sizeof(*p)` | "`sizeof` of an expression as the element size: write `sizeof(T)`" | M8 |
| `n * 4`, `n * sizeof(int) * 2`, `n * m * sizeof(int)` as `ops[1]` not a two-factor product with `sizeof(T)` on the right (the shape test in 1.2 items 2 and 3) | "an allocation size that is not `count * sizeof(T)` for the pointer's type" | M8 |
| `n * sizeof(long)` into `int *` (or any `sizeof` of another type) | "the element size `sizeof(U)` is not that of the pointer's type `T`" | M8 |
| literal count `2 * sizeof(int)`, `malloc(8)`, `malloc(0)`, a folded `K * sizeof(int)`: constant `ops[at]`, product not `sizeof(T)`, today L22291-22299 | "an allocation of a constant number of bytes other than `sizeof(T)` (a literal count: M8, decision 0065 item 1)" | M8 |
| `calloc(n, sizeof(int))`, `calloc(2, sizeof(int))` (`sh.zeroed`, two size params) | "`calloc` of a count (the zero line of a counted block: M8, decision 0065 item 1)" | M8 |
| counted size, pointee a character type | "a counted allocation of a character type (`malloc(n)` and `calloc(n, 1)` for `char`: M4.6)" | M4.6 |
| counted size, pointee a pointer | "a counted allocation of pointers (a heap array of owning pointers: M4.8)" | M4.8 |
| counted size, pointee a structure | "a counted allocation of structures (M8, decision 0065 item 20)" (item 1 table: structures with an array member, an `owning` member or a marked member are M4.8; the others are item 20, which the amendment sends to M8) | M8 (M4.8 for the three kinds) |
| counted size, pointee `bool`, enum, float, other | "a counted allocation of this element type (decision 0065 item 16: one integer type that is not a character type)" | M8 |
| count with a side effect or a call | "a count with a side effect or a call (assign it to a local first)" | M8 |
| counted size under `vlibc_malloc` (Q1) | "a counted allocation through vlibc's allocator" | M8 |
| `malloc(n * sizeof(int))` in a context that is not a direct conversion to `T *` (`void *m = ...`) | unchanged: `heap_call` L22367, the text there already says `(T *)` and `sizeof(T)`; update "write `(T *)name(sizeof(T))`" to name `n * sizeof(T)` too | n/a |

The five pins keep their category and line (`unsupported_expression`, line 11): reject_malloc_size_variable (a bare
variable), reject_malloc_size_wrong_constant (`malloc(8)`), reject_malloc_size_zero (`malloc(0)`),
reject_malloc_size_array (`2 * sizeof(int)`, a folded constant), reject_calloc_size_count. Each takes the path it takes
today; only the text changes. NOTE for the before/after comparison: `scripts/rejections.py` records
`file, mode, category, line` only (see `build/m4.5e2/s5/base/rejected.txt`: 4,477 lines, no message), so a changed
message is invisible to it; it will show only a rejection that disappears (a flip to accepted) or a new one. A message
check of the five pins needs `run_tests.py` (their `expect:` lines carry no text) or a direct `build/cerastes verify`.

## 2. T9: the count's conversion and the product keep record 0022's rows

Record 0022 item 1 (L58-59): "A conversion into an unsigned type whose value does not fit: `conversion`, 'the value may
not fit in `T` (a conversion must be exact)'. It applies to every conversion, implicit or explicit"; unsigned `*` draws
`overflow` ("unsigned `unsigned long` multiplication may overflow (cerastes does not wrap)", selftest.cpp L798 is the
`unsigned int` case of the same row).

How the encoder reaches them. The product is encoded by `binary_arith` (L13175: `a = expr(ops[0])`, `c = expr(ops[1])`,
`finish(e, b_.binary(Mul, a, c, loc))`), the count's generated `cast` by `conversion` (L17720: `b_.convert(to.t, x,
!e->compiler_generated, l)`, the same node for explicit and generated casts; the row is in the Viper backend's
conversion, which sees `Convert` of an `int` to `unsigned long`). Nothing in H1 bypasses either: the counted path calls
`expr(m)` on the multiply node itself (below), so every row of the old path for a product stays, in the old order.

- `int n` negative: `conversion` at the allocation's line (R8, il-inventory L9298: `neg1.c:5: error: conversion`), in C
  and C++ both (0022 item 6: "a `conversion` error for a negative `x` in both modes"), and also for `(size_t)n` written,
  `short`, `long`.
- `size_t n` (no cast): no conversion row; `overflow` at the product when `n` is not bounded (R8).
- `unsigned u`: the conversion is exact; the product `u * 4UL` cannot reach 2^64, its row is provable.
- The rows come BEFORE the view call: the encoder returns `comma(product, call(view, {count}))`, as the existing path
  does for its checked constants (L22339-22345: `c = b_.comma(*it, c, ...)` with the checks in order). A product that may
  wrap is therefore an `overflow` error and the block's `len == n` is only ever stated after the product was shown not to
  wrap, which is the record's argument ("a wrapped product was an error before the view was called").
- Existing pin of the constant analogue: `tests/memory/negative/heap_malloc_size_overflow.c` (`sizeof(int) *
  0x4000000000000001u`, `error overflow @ L11`, both modes). It stays green: `heap_malloc_size_overflow` takes the
  constant path (the front end folded the product, `ops[at]` is `enk_constant`) exactly as today.
- C must-fail tests H1 needs for T9 (names are suggestions for test-mutator-1; none exists at HEAD):
  `tests/memory/negative/heap_array_count_negative.c` (`int n` unconstrained: `error conversion @ the malloc line`,
  `mode: c23, c++20`), `tests/memory/negative/heap_array_count_overflow.c` (`size_t n` unconstrained: `error overflow @
  the malloc line`), a pair for the signed side of the product (`long`/`short`, optional), and the must-verify twin
  `tests/memory/heap_array_count_bounded.c` (`requires(0 <= n && n <= 1000)` on an `int n`, the same body verifies;
  without the bound the first fails; with `size_t n` and `n <= 1000` the second verifies).
- A twin that proves the view really is called AFTER the check: a counted allocation with a wrapping `size_t n` whose
  result is freed at once: the error must be `overflow`, not a `leak`/`invalid-free` (the product row is the first
  row).

## 3. T3: the view cache key

Today `heap_views_` (L22073-22079) is a `std::vector<HeapView>` of `{routine, pointee, fn}`, searched by
`v.routine == r && v.pointee == pointee` at `heap_view` L22113. A one-object call and a counted call of one `T` would
find each other's function. Change (all in this one struct and function):

```
struct HeapView { a_routine_ptr routine; vir::Type pointee; bool counted; vir::Function* fn; };
vir::Function* heap_view(a_routine_ptr r, const HeapShape& sh, const vir::Type& pointee, a_type_ptr edg_pointee,
                         bool counted = false);          // L22106; the two existing callers (L22326 allocation_view,
                                                          // L22461 heap_call) pass nothing
// search: v.routine == r && v.pointee == pointee && v.counted == counted
```

`counted` is only ever true for an allocation view (`sh.allocation == true`), so `free`'s view (`heap_call`, L22461) is
still one per (routine, pointee) and is shared by one-object and array blocks: its contract (`requires p == NULL ||
owns_block(p)`, `deallocates`) is the same text, and the lowering decides per unit whether it is length-generic (record
item 17). Reason text (L22124-22126, copied to the Viper comment at lower.cpp L29190, so it appears in the emitted
`.vpr`): the one-object view keeps `"; typed view: one T (N bytes), decision 0047"` byte for byte; the counted view says
`"; typed view: an array of T (N bytes each), a count n of them, decisions 0047 and 0065 item 16"`. The free view's text
stays "one T" even in a unit where `T` is array-allocated (it cannot know: the encoder may meet `free(p)` before the
counted call, in another function); the lowering's own rows carry the user-facing texts, so only the comment is
slightly stale. A wrongly shared view (key without `counted`) is LOUD, not unsound: the counted call has one argument and
the one-object view none, and `check.cpp` L6357/L6432 reports an argument-count mismatch (exit 3); I did not run it.

## 4. T4: the count reaches the view; the VIR shape

### 4.1 Today
`allocation_view` encodes each `ops[i]` (L22250-22258) and keeps the results only to prepend them as `comma` checks
(L22345); the value is never an argument: `b_.call(v, {}, ...)` (L22339). The view `Function` has no parameter and the
ensures says only `r == NULL || owns_block(r)`, so a counted block would be a trusted contract whose length is
unconstrained (T4).

### 4.2 The proposal (names to be reconciled with `h1-design-il.md`; il-analyst-2 owns the lowering)

In `heap_view`, when `counted`:
```
const vir::Type sz {count_type};                          // the VIR type of the count node = the product's: unsigned long, 64 bits
const int k {f->add_param("n", sz, l)};                   // (n: size_t)
f->params[k].c_type_name = sz.str();
f->block_count_param = k;                                 // NEW field on vir::Function (vir.h, beside `deallocates`, vir.h L996): the allocation's count
// ensures r == NULL || owns_block(r)    -- built exactly as today (L22134-22136); no change to the atom
```
- No `requires 0 <= n` in VIR: `n` is `size_t`, so the lowering gets `0 <= n` from the formal's type; and the encoder only
  ever passes a value whose conversion row already held. If the lowering wants the record's literal text (`requires 0 <=
  n`), it adds it.
- `check.cpp` needs: an allocation view may have exactly one integer parameter when `block_count_param >= 0`; the vlibc
  rule at check.cpp L2302 (`f.params.empty()`) is relaxed for it or the counted `vlibc_malloc` stays refused by the
  encoder (Q1: my default is refused, so check.cpp's L2302 stays).
- The block part (`len(block_of(res)) == n`, the token, the liveness cell, the quantified permissions and
  `flag ==> range`) is the lowering's, read from `block_count_param`; the encoder emits no `len` expression.
- At the call: the argument is the count, and the SAME `Expr*` node as the product's left operand (vir.h L13:
  "Expression nodes are immutable and may be shared (a DAG is fine)"), so there is one encoding of the count (one set of
  checks, one position) and two uses of its value. In place of the `checked` vector:

```
// counted path, in allocation_view (new), after the recognizer accepted `m` = ops[at] with operands mo[0] (count), mo[1] (sizeof const)
const Expr* cnt  {expr(mo[0])};                                   // the count as size_t, its own rows (0022: conversion)
const Expr* elem {expr(mo[1])};                                   // the sizeof literal: no rows
if (cnt == nullptr || elem == nullptr) return nullptr;
const Expr* prod {finish(m, b_.binary(vir::BinaryOp::Mul, cnt, elem, loc_of(m->position)))};  // the product's rows (0022: overflow)
if (prod == nullptr || cnt->type != prod->type) { reject(...); return nullptr; }              // count and product share one type
vir::Function* v {heap_view(r, sh, *to.t.pointee, pt, /*counted=*/true, cnt->type)};
// strict_init / strict_owner rejections exactly as L22327-22337
return b_.comma(prod, b_.call(v, {cnt}, loc_of(call->position)), loc_of(call->position));     // product first, then the call
```
Because `prod` is built from `m`'s operands directly, `binary_arith`'s own two checks (`reject_two_enumerations`, the
enumeration check) are repeated by hand: an enum-typed count is already refused by `conversion()`. If `expr(m)` is
preferred over the hand-built product (shorter, identical rows), call `expr(m)` for `prod` and obtain `cnt` as
`prod->a` (the `Mul` node's left child); both give the same node. I recommend `expr(m)` plus `prod->a` after asserting
`prod->kind == Expr::Kind::Binary && prod->bop == vir::BinaryOp::Mul` (otherwise `internal_error`), so that no row of
`binary_arith` is reimplemented.

Order of evaluation: `comma(prod, call)` evaluates the product (and its rows) first; the call after. In the existing
path the checks are prepended in the same way (L22339-22345), so the lowering already handles this shape.

### 4.3 Alternative I considered and do not recommend
Pass the BYTES (`prod`) to the view and let the lowering state `len(block_of(res)) == bytes / sizeof(T)` with
`requires bytes % sizeof(T) == 0`. It threads a single value, and so needs neither the `first_effect` refusal nor a
shared node, but it departs from the record's text for the view (`(n: Int) ... len == n`), adds a division and a modulus to
the trusted contract (a proof goal and a trigger risk in Z3), and still needs the element size at the view. Left to the
orchestrator.

## 5. The re-pointing list: every `M4.5e2` in `src/backend/encode.cpp` (30 occurrences at HEAD; 28 lines)

`kPointerArithmetic` (L2484) and `kPointerArithmeticAnnotations` (L2490) are both `true`, so a text in the closed
branch is dead code. I marked each occurrence LIVE (reachable: a user can see it) or DEAD (selected only by a false
constant) or COMMENT. "H1" means H1 changes it.

| line | what | status | home after this row |
|---|---|---|---|
| 178, 180, 182 | `describe_operation` for `padd`, `psubtract`, `pdiff` ("M4.5e2, decision 0059 item 1") | DEAD (only reached via `pointer_arithmetic_refusal` with `kPointerArithmetic` false, L2648; and at L20598 the same function is used) | none to name: delete with the constants, or M8 if kept; not H1 |
| 2672 | `annotation_arithmetic_refusal` closed branch ("a contract, a loop invariant, a measure or a `check` (M4.5e2, Part C...)") | DEAD | as above |
| 8825, 8847, 8961, 8963 | pointer argument of a `pure` call / quantifier: closed branches | DEAD | as above (the live branches already say M8) |
| 13396 | `<`, `<=`, `>`, `>=` of pointers where no position builds it: "...in a contract, a loop invariant, a measure, a `check`, a `pure` function's body or an expression the compiler folded to a constant (M4.5e2, Part C, decision 0065 item 7)" | **LIVE**: the second arm of `!annotation_why.empty() ? annotation_why : kPointerArithmetic ? this : ...` | the record does not say per position: `pure` function body / quantifier function: M4.5f1 (item 1's table); folded address pair: M8 ("a difference and an ordering stay closed inside any folded constant", item 2); I need the owner/orchestrator to say whether to split the text (Q5). Not H1 |
| 13397 | the third arm | DEAD | |
| 15180 | `invariant_atom`: "a local or an element: M4.5e2; a global: held in every loop's invariant already" | **LIVE** | M8, theme (c) "the rest" (an element atom or a cell atom in a loop invariant: item 14's range atom in an invariant is M8); not H1 |
| 16677, 16678 | quantifier pointer argument (arms 2 and 3) | DEAD | |
| 20201 | `&p[e]` in a contract (arm of `kPointerArithmeticAnnotations`) | DEAD | |
| **22270** | allocation size not a constant: "...until M4.5e2 (decision 0047 item 2)" | **LIVE, H1 changes it** | M8 (section 1.3 rows 1 to 4, 7 to 11) |
| **22297** | constant size other than `sizeof(T)`: "...is supported until M4.5e2 (decision 0047 item 2)" | **LIVE, H1 changes it** | M8 (literal counts) |
| 22565 | `spec_block_atom`: `owns_block(E)` of something that is not a parameter, a global or the result: "(a local or an element: M4.5e2, decision 0054 item 2)" | **LIVE** | item 18 (record L893-L900): `owns_block(&p[i])`, `owns_block(p + i)` "rejected at the annotation (an element is never the start of an allocation)" and `owns_block` of a local object's address "names no session" (question 471). I find NO such text in `src/backend/encode.cpp` (grep "never the start of an allocation": nothing), so today these forms reach this M4.5e2 text, fail closed. H1 should change it to item 18's text (decision for the orchestrator, Q6) |
| 22653 | `invariant_block_atom`: same, in a loop invariant | **LIVE** | the same as 22565 |
| comments only | L5655, 8730, 11083, 13720, 13864, 15886, 16017, 16053, 16375, 16469, 17831, 18304 | COMMENT | 5655/11083: heap arrays of structures with array members = M8 (record 0064 item 15); 18304 (`owning(n)` on a variable) = M8 (item 22); 17831 (`old` outside an `ensures`: "M4.5e2 lifts it") = built for item 14's `inc_all` form, else M8; 8730 (a call under a quantifier's binder) = M4.5f1 (pure functions); the rest are the quantifier-shape limits of questions 259 and 261: M8, theme (c). Not H1; text only, no test can pin a comment |

Test-side count (not my file): `grep -rl "M4.5e2" tests` finds 73 files; the five H1 pins' `Pins:` lines say "re-expected by
M4.5e2 (n * sizeof(T) and block contents)" and are to be re-pointed to M8 (handoff section 4 pre-approval, message/Pins
only).

## 6. Every way an n-slot block can leave the function (what the encoder builds; what each draws today; what is reachable after H1)

TODAY an n-slot block cannot exist: the size check at L22262-22299 refuses every size but `sizeof(T)`. So no row below
"draws" anything for an n-slot block today; each path draws only what it draws for a ONE-object block. What matters is
which rows then speak about an array. Anchors are in `src/vir/lower.cpp` (il-analyst's) and are only cited.

| exit | encoder code | rows that decide (lowering) | what an n-slot block draws once the size check opens |
|---|---|---|---|
| `free(p)` | `heap_call` L22367, the `free` view (`deallocates`) | token and offset rows, then `block_cells`' cells (L8743) | T1/T2: slot 0 only unless the lowering makes the rows length-generic (item 17); H1's lowering |
| a call of a callee whose parameter is `cerastes_owns_block(p)` | `spec_block_atom` L22469 builds the `OwnsBlock` atom, the call's block site is built by the lowering | `block_rows` L9081 ("the lengths of a block": `len == 1`) is `internal` today | an `internal` row a wrong program can then reach (trap 8): must become item 17's `permission` row "passes p, which may be an array of objects, where one object is owned" |
| `return p` where the function `ensures(result == NULL \|\| owns_block(result))` | same atom on the result | `block_rows` at the return, `len == 1` | the same `internal` row; same fix |
| store into an owning local (`int *owning q = p` / `q = p`) | owner stores recognised in the assignment encoders; `owner_by_name` L18551, `owner_result_allowed` L18500, `reject_owner_result` L18616 only decide where a call RESULT may go (strict owner) | the owner value rows (`owner_value`, lower.cpp L4159 to L4413): carriers state `len == 1` | `internal` today; item 17: `permission` "owning v receives the start of an array; write `owning(n)`" |
| store into an owning member or global | same, through `MemberAddr`/`GlobalAddr` | owner rows; `owner_alias_rows` (L4578) covers address-taken owning locals only (record item 18, "as built after session 1") | the same row; for a store through an `int **` alias into an owning member or global no value row is reached: item 18's argument (every row where a token leaves carries `offset_of == 0`) must be re-checked for n-slot blocks; `free(*pp + 1)`-style interior values are `invalid-free` at the offset row |
| `p = (int *)malloc(n * sizeof(int))` overwriting an owner that holds a block | assignment encoders | leak rows | as for one object |
| a conversion that changes the pointee (`(char *)p`, `free((char *)p)`) | `pointer_conversion` allows only qualifier additions and null | none (rejected at the encoder) | refused today and after; no change |
| `realloc(p, ...)` | rejected: `call_without_contract` (L17612) | | refused; M8 |
| a callee `f(int *owning p, int n)` taking `owning(n)`; `owns_block(p, n)` | rejected (items 21, 22: M8) | | refused |
| a loop that frees or reassigns an owner | loop exemptions in the lowering | item 18 as re-argued in session 4 (B2) | **the trap named for H1's re-argument** (record L901-L906) |
| `main`'s end or a scope end holding a block | leak rows (one token per block) | | `leak` as for one object |

REACHABLE after H1 opens the check: all of the above except the three refused ones. Every one of them is lowering work
(`block_rows`, the owner value rows, the loop exemption terms); the encoder adds nothing but the counted view. My
recommendation (soundness): H1's lowering makes each reachable `internal` row either a user row or a rejection BEFORE the
encoder opens the check, and the order the orchestrator planned (il-analyst first, I thread the count after) does that.

## 7. Risks and questions

### Fail closed or unsound, first
- **UNSOUND if missed: a count with an effect, evaluated twice.** Closed by 1.2 item 4 (`first_effect`). Also a `volatile`
  count read twice could differ; I did not check whether `expr` already refuses volatile reads (grep "volatile" in
  `value_type`); the implementer should test `volatile int n` and refuse it with the effect message if it is not.
- **UNSOUND if missed: the view called before the product is checked.** The `comma(prod, call)` order (4.2) puts every row
  of the product (the count's `conversion`, the product's `overflow`) before the call. A test that frees the result at once
  proves it (section 2).
- **UNSOUND if missed: `len == n` for a count that differs from the one the product used.** The shared node (4.2) makes
  them one value; a lowering that re-encodes the count (reads `n` again after the call) would not, but the VIR argument is
  evaluated before the call executes.
- **UNSOUND if missed: the element size.** `len == n` means n elements of `T`; `n * sizeof(T)` bytes is what C
  allocates. The recognizer's `f_identical_types` (1.2 item 3) is what ties them: a `sizeof` of another type is refused,
  never "approximated". `malloc(n * sizeof(long))` into `int *` (twice the memory) would be safe but is refused (M8) because
  the model has no spelling for it.
- Fail closed: a wrongly keyed cache (T3) is an arity mismatch in `check.cpp` (exit 3), not a wrong verdict.
- Fail closed: every neighbouring spelling (1.3) keeps rejecting.
- A zero count (`n == 0`): block of length zero; `free` of it must verify; `p[0]` must draw the bounds row. Both want
  tests (the plan's list names the zero count).
- Rows are duplicated (the count's conversion appears both in the product and, by the shared node, wherever the lowering
  re-reads it); Silicon deduplicates the failure, so a user sees one error. Time cost only.
- `rejections.py` cannot see message changes (1.3 note): the "only listed message changes" check of the run list needs
  a message-aware pass over the five pins (their `expect:` lines carry no text). I propose `run_tests.py` on the five plus
  `build/cerastes verify` once each; nothing else changes their category or line.

### Questions for the orchestrator (each fail closed unless stated; my default in brackets)
- **Q1.** Is `vlibc_malloc(n * sizeof(int))` (C only; the platform `malloc` is the consumer: tutorial, merge sort) in H1?
  [No: refuse it with the M8 text; it avoids check.cpp L2302's "no parameter" rule and one more allocator in the view
  cache. Fail closed.]
- **Q2.** A count with a call or an effect: refused (M8) [as written]; the merge sort needs `n`, `mid`, `len` as locals.
- **Q3.** Is a written `(size_t)n * sizeof(int)` accepted? [Yes: the count operand is any expression; the explicit cast is
  checked exactly as the generated one (0022 item 1). The briefing's "`n * sizeof(T)` spelling only" read as "the sizeof is
  on the right", not "no cast".]
- **Q4.** Which integer types are "characters"? [`ik_char`, `ik_signed_char`, `ik_unsigned_char` refused; `bool`, enums,
  `wchar_t`, `char8_t`, `char16_t`, `char32_t` refused too: accepted are `short`, `int`, `long`, `long long` and their
  unsigned forms only. The implementer probes `wchar_t`/`char16_t` once (their `int_kind` and the `tk_integer` fields) to
  be sure none is accepted by the range test.]
- **Q5.** L13396's live text (ordering comparison where no position builds it): split into M4.5f1 (pure/quantifier
  function) and M8 (folded constant), or keep one text? The record names M4.5f1 for the first and is silent for the
  second. Not H1; a text-only follow-up in the row's close. [One text naming M4.5f1 and M8.]
- **Q6.** Item 18's two annotation rejections (`owns_block(&p[i])`, `owns_block(p + i)`, and a local object's address) are
  not built as separate texts (22565, 22653 are the live refusals, fail closed, with the M4.5e2 text). Does H1 write item
  18's texts ("an element is never the start of an allocation")? [Yes, text-only, with a must-fail test each, since an
  n-slot block makes `p + 1` a real interior pointer; today's refusal already covers it, so this is wording and pins, not
  soundness.]
- **Q7.** The free view's reason text stays "one T" in a unit where `T` is array-allocated (3). OK? [Yes; the rows' own texts
  carry the user-facing wording.]

### What the lowering (il-analyst-2) must tell me before I build
1. The name of the VIR field that marks the counted view (I propose `Function::block_count_param`, an `int`, -1 when none,
   beside `deallocates` at vir.h L996) and whether `check.cpp` L2232-2306 is relaxed for it.
2. Whether the lowering reads the count from the call's argument (the VIR `Call` node's `args[0]`) or from the view's
   formal; the Viper method takes it as `n: Int`.
3. Whether it wants `requires 0 <= n` as a VIR clause.

### Build order for the implementer (a fresh edg-backend can do it from this note)
1. `HeapView` gets `counted`; `heap_view` gets the two new parameters (`counted`, the count's VIR type) and the counted
   branch (4.2); the one-object view and its reason text are untouched (check by regen: no diff).
2. `allocation_view`: the recognizer (1.2) and the counted path (4.2) BEFORE the existing loop; the existing loop and the
   constant path unchanged except the two texts (22270, 22297) and the `calloc` text.
3. The neighbouring-spelling refusals (1.3), each with its own text and an `expect: rejected` test (the five pins plus
   one per new row, including the character, pointer and structure pointees and the effect).
4. Build under both locks; verify `tests/memory/heap_*` are byte-for-byte unchanged (regen against
   `build/m4.5e2/s4/final/regen`), then the new tests once each, timed.
