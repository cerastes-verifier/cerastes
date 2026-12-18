# Part H, the encoder side (record 0075 item 16): edg-backend-h's design

Marks: [R] read in code or output I produced this session (file:line or the command); [I] inferred. W = the worktree,
S = `$W/build/m4.6/s6`. Nothing under `src/` edited. Probes and scans: `$S/edg-backend-h/` (`probes/`, `iltree.py`,
`scan2.py`). The VIR side is `$S/part-h-vir.md` (il-analyst-h, written at the same time: it did not exist when I wrote this;
section 3 states what I hand over and what I need, each marked "NEEDS il-analyst").

## 0. Outcome and decisions needed

The encoder side is small: **one function changes shape (`counted_size`), one new call builder (the count that is not a
product), one line of the view (`heap_view`'s zero line and its guard), and one new string root** (a pointer local
initialized from a counted character block). Everything else (`free`, loops, borrows as a range, the owner rules) is the
`int` block's machinery keyed by the VIR integer type, reached unchanged. About 150 lines in `encode.cpp`, no new
diagnostic tag, no new `Diag`.

Decisions for the orchestrator (my recommendation first; none blocks the design):

- **D-H1 (STOP-class: an existing `expect:` line cannot hold).** The plan and the briefing say
  `tests/memory/negative/own_payload_reject_string.c` "keeps its `expect:` line (refused now by the payload rule)". It
  cannot: its line is `rejected cerastes-unsupported_expression @ L23`, the `malloc((unsigned long)n * sizeof(char))`,
  which Part H builds. What happens after is what an `int` payload does today: I ran the `int` twin of the file
  (`$S/edg-backend-h/probes/pay_int.c`, `char` -> `int`, `CERASTES_OWNING int *name`) on the frozen c2 binary: **exit 1,
  `pay_int.c:28: error: permission: owning field `l->name` receives the start of an array: an owner holds one object (an
  owner of an array: M8)`**, at the store `l->name = p` (verification failure at line 28 there, 8 s), not a rejection at the
  allocation [R: command in section 9]. So after Part H that file's verdict becomes `error permission @ <the store line>`.
  Per invariant 1 and rule 2 I change nothing. Options: (1) **recommended:** the test-mutator rewrites the file as
  `error permission @ L28` after the first run, with the reason in its header and the change listed (the program stays a
  pin of "a string payload is M8", now failed closed by the owner rows, which already name M8), or retires it and writes
  `heap_char_reject_owner_store.c`; the orchestrator (or the owner) approves the `expect:` change first; (2) keep the
  rejection at L23 by an encoder rule that refuses, at the allocation, a counted character block whose pointer local is
  later stored into an owner (a lookahead over the function body: five owner write paths, 0065 item 18): not recommended,
  larger than the whole Part and it makes `char` and `int` differ for no soundness reason.
- **D-H2 (literal counts, not built; default refuse).** `malloc(16)`, `calloc(16, 1)`, `malloc(16 * sizeof(char))`
  (the front end folds all three to a constant, section 1) stay refused (`a constant allocation size other than
  sizeof(T)`: M8, today's text, unchanged), exactly as for `int` (0065 item 1: "a literal count: M8"); record 0075 item 16
  says `malloc(n)`, `calloc(n, 1)`. A user will meet `char *buf = malloc(16);` (a literal is the bytes' count and no
  information is lost for `char`). Building it is small (count = the folded constant, the view's `n` the same constant;
  the `malloc(1)` and `calloc(1, 1)` spellings keep the one-object path) and sound; I did not, because the plan's §1 does
  not list it (deviation rule). **Recommend asking the owner now**: "prefer completeness" (the memory note) points to
  building it. If yes it is +30 lines and 6 tests.
- **D-H3 (what `malloc(n)` accepts).** For a character target the byte count is the argument as the call converts it; I
  accept **any integer expression that is not a product, a constant, a call, an effect or a `volatile` read** (so
  `malloc(n)`, `malloc(n + 1)`, `malloc(n << 2)`, `malloc(c ? a : b)`, `malloc(*pn)`), the H1 rule for a count
  (item 16 of 0065), because the record names `malloc(n)` with `n` a count. A product (`malloc(w * h)`, `malloc((size_t)(w *
  h))`) is refused as a count of more than one factor (0065 item 16), M8. `malloc(strlen(s) + 1)` is refused (a call in a
  count is read twice, 0065's rule): the user writes `size_t len = strlen(s) + 1;`. Confirm.
- **D-H4 (calloc's size operand).** `calloc(n, 1)` and `calloc(n, sizeof(T))` reach the encoder as the same node: a
  constant `1UL` (section 1), so the test is "an integer constant whose value is 1 and the pointer's type is a character
  type", positively identified by value. `calloc(n, sizeof *p)` is accepted too (also the constant `1UL`), while
  `malloc(n * sizeof *p)` stays refused by H1's rule (expression `sizeof`): harmless, but say so in the page. `calloc(1, n)`,
  `calloc(sizeof(char), n)`, `calloc(n, m)`, `calloc(n, 2)` are refused (section 5).
- **D-H5 (a heap pointer assigned after its declaration is not a string root).** The tie is made at the declaration
  (`char *p = calloc(n, 1);`), as item 6 (iv)'s ties are; `char *p; p = malloc(n);`, `char *p = NULL; p = malloc(n);`
  and any later reassignment other than a step are refused at the string call with the existing text ("no declared root",
  or the settle text). That is the existing fail-closed rule; a heap block assigned after declaration is a call-argument
  route that verifies as a *range* (`reads_range` callee) and is refused only as a *string*. Confirm; the alternative
  (tie on assignment) is a second site (`note_local_write`) and a design of its own.
- **D-H6 (not asked, noted).** `unsigned char *p = calloc(n, 1)` is a counted block (built) but cannot be passed to
  `strlen(const char *)`: the string parameter's element type (`schar` cells) differs from the block's (`uchar`), refused as
  today for a `unsigned char` array (`element_ok`). Same for a `signed char`/`char` mix? No: `char` and `signed char` are
  the same VIR integer type (VIR interns by bits and signedness, `encode.cpp:21336`), so they pass each other [R].
  `unsigned char` blocks get ranges, loops and `free`.

## 1. Evidence: what the front end hands the encoder (saved under `$S/edg-backend-h/probes/`)

`--il_display` of `m1.c` (C23) and `m2.cpp` (C++20), through `iltree.py` (a tree printer I wrote over the listing; the raw
listings are `m1.c23.il`, `m2.cpp.il`; I used the frozen c2 `cerastes-fe` through its wrapper, `. build/env.sh; .
$S/frozen/c2/env.sh; $S/frozen/c2/cerastes-fe.sh --c23 --il_display m1.c`). The trees (init expression of each local) [R]:

| Source | Tree under the generated/written cast to `T *` (the encoder's `allocation_view` operand) |
|---|---|
| `char *a = malloc(n)` (int `n`) | `call(malloc, cast(gen, size_t)(var n))`; the cast to `char *` is generated in C |
| `(char *)malloc(n * sizeof(char))` | `call(malloc, multiply[unsigned long](cast(gen)(var n), constant 1UL))`: **the multiply is NOT folded**; the `1UL` is `sizeof(char)` folded (its `expr` is the `enk_sizeof`, `folded_sizeof`) |
| `unsigned char *c = malloc(m * sizeof(unsigned char))` (size_t `m`) | `multiply(var m, constant 1UL)` |
| `signed char *d = malloc(ll * sizeof(signed char))` (long long) | `cast(gen, size_t)(multiply[unsigned long long](cast(gen)(var ll), constant 1ULL))`: the existing wrapping `counted_size` peels |
| `char *e = calloc(n, 1)` | `call(calloc, cast(gen, size_t)(var n), constant 1UL)` |
| `char *g = calloc(m, sizeof(char))` | `call(calloc, var m, constant 1UL)`: identical to `calloc(m, 1)` |
| `malloc(16)`, `malloc(16 * sizeof(char))`, `calloc(16, 1)` | a constant `16UL` (the product folded; `calloc(16, 1)`: constants 16UL and 1UL) |
| `malloc(sizeof(char) * n)` | `multiply(constant 1UL, cast(gen)(var n))`: a constant on the left (H1's "a count written after sizeof") |
| `malloc(n + 1)` | `cast(gen, size_t)(add(var n, constant 1))` |
| C++ `(char *)std::malloc(n)`, `static_cast<char *>(std::calloc(n, 1))`, `(char *)calloc(n, sizeof(*e))`, `(char*)malloc(n * sizeof *e)` | the same trees; the cast to `char *` is written (`eok_cast`, not generated) in C++; `sizeof *e` is also constant `1UL` (its original is a `sizeof` of an expression) |

So the four listed spellings are three IL shapes: the **multiply** (existing path), the **bare count** (`malloc(n)`:
`call(malloc, count)`) and the **two-argument count** (`calloc(n, 1)` and `calloc(n, sizeof(T))`: the same node). C23 and
C++20 differ only in whether the cast is written. `sizeof(char)` is folded by the front end to the constant `1UL` but the
multiply with a variable is kept (so `counted_size`'s `folded_sizeof` finds the `enk_sizeof`; no change there).

**Baseline verdicts of the frozen c2 binary** (`$S/edg-backend-h/probes/b_*.c`, one file per spelling, `--std=c23`, with
the regeneration hook so Silicon is not run; 17 files). [R] Rejections, the texts quoted (position: the allocation line):
- `malloc(n)` (char and int target alike): "an allocation whose size is a bare variable or a call: write `n * sizeof(T)` for
  the pointer's type `T` (decision 0065 item 1; the other spellings of an allocation size: M8)".
- `(char *)malloc(n * sizeof(char))`, the `signed char` and `unsigned char` forms: "a counted allocation of a character
  type (`malloc(n * sizeof(char))`: M4.6, decision 0065 item 1)".
- `calloc(n, 1)`, `calloc(m, sizeof(char))`, `calloc(sizeof(char), m)`, `calloc(n, n)`, `calloc(m, sizeof(int))` (an
  `int *`): "`calloc` of a count (the zero line of a counted block: M8, decision 0065 item 1); the counted spelling is `(T
  *)malloc(n * sizeof(T))`, whose block holds indeterminate values".
- `malloc(16)`, `calloc(16, 1)`: "a constant allocation size other than `sizeof(T)` (a literal count: M8, ...): 16 bytes
  converted to a pointer to `char` (1 bytes)" / "`calloc` of a count (...): 16 bytes ...".
- `malloc(m + 1)`: "... not `count * sizeof(T)` ... (a sum, a product with another factor, a constant factor)"; `malloc(m * m)`: "(a
  product with another factor, a constant factor, no `sizeof`)".
- Accepted today (one object): `malloc(1)`, `calloc(1, 1)`, `malloc(sizeof(char))` (Silicon not run: the hook stops it).

## 2. `counted_size`: the character and bare-count cases, and their order

Today (`encode.cpp:31534-31731`): zeroed or two size parameters -> constants only; one size parameter that is a
constant -> not counted; vlibc -> refuse; the IL must be a multiply; its right operand a folded `sizeof(T)` of the pointer's
type; the left not a constant; the left not itself a product; the element type (the eight integers; **a character type is
refused** here); the count has no effect, call or `volatile` read; -> `Counted`.

New (the order is the point: a bare count must be tested only after "constant" and "vlibc", and a `calloc` must be taken
before the `size_params.size() != 1` branch refuses it). `chr` is `edg_character_type(pt)` (`:21337`: `char`,
`signed char`, `unsigned char`, through typedefs, so `uint8_t`; not `char8_t`, `wchar_t`, `char16_t`, `char32_t`, `bool`,
enumeration). Signature: `CountedSize counted_size(call, ops, name, pt, sh, an_expr_node_ptr* count_arg)`; `*count_arg`
is the operand the count is read from for the two new spellings (null for the multiply spelling).

1. **`calloc` (`sh.zeroed`)**, only when `sh.size_params.size() == 2U`:
   - `!chr`: today's loop, unchanged (constants -> `NotCounted`; else the old refusal), text amended only to say
     "`calloc(n, 1)` of a character type is built (record 0075 item 16); for another type the zero line is M8".
   - `chr`, both operands constants -> `NotCounted` (the one-object / literal-count path: `calloc(1, 1)` accepted,
     `calloc(16, 1)` refused with today's text: D-H2).
   - `chr`, the size operand (`ops[2]`) a constant and the count operand (`ops[1]`) not: the allocator `Vlibc` ->
     refuse ("`vlibc_calloc` of a count: ... M8"); the constant's decimal value != "1" -> refuse (T2 below); else
     `*count_arg = ops[1]`, then step 4's effect and `volatile` checks on `ops[1]`, then `Counted`.
   - `chr`, the size operand not a constant (`calloc(n, m)`, `calloc(sizeof(char), n)`, `calloc(1, n)`) -> refuse (T3).
   - The constant is read through the existing `constant_integer` lambda and `decimal_value` (the value `1` is the
     element size of every character type).
2. `sh.size_params.size() != 1U` otherwise (an allocation of another shape): today's behaviour (kept).
3. The one size operand `at`: a constant -> `NotCounted`; `Vlibc` -> refuse (today's text).
4. **The multiply spelling** (`m = peel_generated_conversions(ops[at])` is an `eok_multiply` of two operands): unchanged
   up to the element type; **the only change is the element-type branch**: the `ik_char`/`ik_signed_char`/
   `ik_unsigned_char` refusal ("a counted allocation of a character type ... M4.6") is deleted; character types now reach
   the effect and `volatile` checks and `Counted`. (`char8_t`, `wchar_t`, `char16_t`, `char32_t` stay in the earlier
   `else` and are refused, M8; `heap_array_char16.cpp`, `heap_array_wchar.cpp` keep their verdict.) *Order inside the
   multiply path is unchanged*, so every H1 refusal (a count after `sizeof`, `sizeof` of an expression, another type's
   size, a literal count, a product count) fires before the element type, for a character target as for an `int`.
5. **The bare count** (not a multiply): `chr` only (else today's refusals: "a bare variable or a call", "a sum ...";
   text for the non-character case amended to add "`malloc(n)` is a count of bytes: it is a counted allocation only for a
   character target, record 0075 item 16"). Then, in this order: (a) the count's EDG type is an integer type (not floating,
   pointer, `bool` or enumeration: `m->type` after the peel of generated conversions; a floating `malloc(x)` is already a
   conversion `expr()` rejects, kept as the backstop); (b) the count is not a product, looking through every cast (the
   existing loop of the multiply path, applied to `m`): refuse "a count that is itself a product ... M8"; (c) the
   effect/call/`volatile` checks of the multiply path (`first_effect`, `literal_write_under`, `reads_volatile`), same texts;
   then `*count_arg = ops[at]`, `Counted`.

**What the order buys, one line each.** `malloc(n)` into an `int *`: step 5's `!chr` -> today's text (pins
`heap_array_size_bare_int.c`, `reject_malloc_size_variable.c`, `heap_array_size_call.c` keep). A constant byte count is
`NotCounted` before any count is built (D-H2). A `vlibc_malloc(n)` is refused at step 3 for every type. A product of two
operands that is not `n * sizeof(T)` (`malloc(w * h)`, `malloc(n * 4)`) is the multiply path's refusal, not a count.
`malloc(sizeof(char) * n)` is "a count written after `sizeof(T)`".

**The element size and overflow.** `n * sizeof(char)` is `n * 1UL`: the product cannot exceed `n`, so record 0022's
multiplication row (`overflow`) is provable for every `n` (a test pins an unbounded `size_t` count that verifies) [I; the
probe will be the test]. A negative `int` or `long long` count draws record 0022's `conversion` row at its conversion to
`size_t`, in all four spellings, because the count is encoded through `expr()` before the view is called (section 3): in the
bare and two-argument spellings the generated `cast(gen, size_t)` is inside `ops[at]` (`malloc(n)`) or `ops[1]`
(`calloc(n, 1)`), exactly where H1's product has it [R: the trees of section 1]. A zero count gives a block of length 0
(0065 item 16: accepted, freed by `free`; `p[0]` is `out-of-bounds`). A count of the unsigned types or `size_t` has no
row. A count expression that wraps in its own type (`n + 1` for `INT_MAX`) draws its own `overflow` row first (the sum is
encoded as written) [I].

**Texts** (all `Diag::unsupported_expression` at the call's position, as today):
- T2 (`calloc(n, K)`, `K` a constant != 1, character target): "`calloc` of a count with the element size `K` for a pointer to
  `T` (1 byte): write `calloc(n, 1)` or `calloc(n, sizeof(T))` (record 0075 item 16)".
- T3 (a non-constant size operand, or the count constant and the size not): "`calloc` whose second argument is not the
  constant `1` or `sizeof(T)` of the pointer's character type (`calloc(n, m)`, `calloc(sizeof(char), n)`, `calloc(1, n)`:
  M8, record 0075 item 16)".
- The product-count text for a bare count: today's "a count that is itself a product (`n * m * sizeof(T)`) ..." with
  "(`malloc(w * h)`)" added.
- The old refusals' wording is unchanged where it is still reached; the **only deleted text** is "a counted allocation of a
  character type ... M4.6" (plus the M4.6 names in `heap_call`'s hint line `:31955`: its "`(T *)name(n * sizeof(T))` for an
  array" gains "or `(T *)malloc(n)` for a character type").

## 3. What the encoder hands the lowering, and what I need from il-analyst-h

**The call node: unchanged in shape.** `comma(checked, call(view, {count}))` for every counted spelling, `view` the
counted view for the routine and the pointee, `count` a node of the checked expression. For the two new spellings
`checked = expr(count operand)` (the argument as the call converts it to `size_t`), `count = checked` stripped of
`ReportAt`; for the multiply spelling today's `counted_allocation`. A new builder:

```cpp
// the count is the argument itself: `malloc(n)`, `calloc(n, 1)` (record 0075 item 16)
const Expr* counted_count_allocation(cast, call, r, sh, pt, pointee, an_expr_node_ptr count_operand);
```
(`prod = expr(count_operand)`; refuse if null or `!prod->type.is_int()`; `core` = `prod` without `ReportAt`;
`v = heap_view(r, sh, pointee, pt, &core->type)`; `allocation_context_ok`; `b_.comma(prod, b_.call(v, {core}, l), l)`.)
The same node is read twice (the check and the view's argument), the reason for step 5(c); `expr()` of the operand
carries every row of 0022 once per read, as the multiply path does.

**The view** (`heap_view(..., count_type)`): the guard at `:31356` (`counted && (... sh.zeroed || ...)`) becomes
"`counted` requires an allocation of the Platform allocator with an integer pointee, an integer count, and `sh.size_params.size()
== 1` for `malloc` **or** `sh.zeroed` with 2 size parameters and a character pointee (then the view has the one parameter `n`,
the count operand); anything else is an internal error". One view per (routine, pointee, counted): `malloc` and `calloc`
are different routines, so two views. `trusted_reason`: "...; typed view: an array of `char` (1 byte each), a count n of
them, decisions 0047 and 0065 item 16, record 0075 item 16" (+ ", every element zero" for `calloc`). `requires 0 <= n`
unchanged.
- **NEEDS il-analyst (the zero line).** I propose the carrier be **the counted atom**: `Builder::counted_block_atom(ptr,
  count, loc, bool zeroed = false)` (a new defaulted 4th parameter; `Expr` gets one `bool` the printer shows, or an
  existing spare field) and `heap_view` builds `rhs = counted_block_atom(result, n, l, sh.zeroed)`, `ensures r == NULL ||
  owns_block(r, n[, zeroed])` and **no other change**: not a conjunct built from VIR comparisons, because VIR has no
  quantifier over a pointer's elements outside `pure` applications and the cells' flag and value are the lowering's
  (S61 (d): the fixture's one row is `forall k in [0, n) :: flag(res[k]) && v(res[k]) == 0`, under the `res != null`
  guard of the `ensures`). The calloc view's `result_init` is `None` (cells are initialized): `check.cpp`'s
  `counted_block_rule` today requires `RefToUninit` and an integer pointee of 16, 32 or 64 bits: it needs (a) `bits == 8`
  and non-enumeration (a character, never `bool`: VIR has no bool integer) added, (b) `RefToUninit` **xor** `zeroed`,
  (c) `zeroed` allowed only with a counted atom and only in a view named `calloc` (the allocator `Platform`). If you
  prefer another carrier (a `Function::zeroed` flag, a distinct atom kind), say so in your file: my change is the one
  expression in `heap_view` and the guard; nothing else of mine depends on the choice.
- **NEEDS il-analyst:** `array_allocated` keyed by the VIR integer type for 8-bit (`lower.cpp:953`, `:2808`): `char`
  and `signed char` are one VIR type, `unsigned char` another [R: `encode.cpp:21336` comment]; the three
  cell fields `v_schar`/`v_uchar`; the `free` view and loops per type unchanged by me.

**The string root.** A new `vir::StrRoot::HeapBlock` (NEEDS il-analyst: enum, `check.cpp` L-rules at `:9471`, the
lowering's `else if (sa->kind == StrRoot::Array)` neighbour at `lower.cpp:17926`). Shape:

- `StrArg { param, kind = HeapBlock, root = the `Call` node of the counted view }` (the second operand of the `comma`
  `allocation_view` returned: a node that names the view and the pointee, so `check_program` can validate it without
  any local: `root->kind == Kind::Call`, `root->callee` bodiless, trusted, `Allocator::Platform`, one counted atom, pointee
  equal to the callee's string parameter's pointee).
- The argument `args[param]` is any pointer expression of the callee's parameter type (`p`, `p + i`, `&p[i]`: the
  shapes `string_shape` already passes for `Array`); the lowering reads it as a bound value `t`, as for `Array`, with
  `end = len(block_of(t))` in place of `offset_of(first) + count` (the block of a counted view has length `n`, so for a block
  the function owns `end` is the block's end), and the same wildcard read row and `str_fz_<field>` application (S61 (d)'s
  row: `str_fz(block, off, len(block)) - off`; the permission row "searches ... for the terminator ... without holding
  every element up to the end of its buffer" fires when the block is no longer held (freed, handed away)).
- The root only chooses the derivation shape: a mis-identified root can make a correct program fail, never verify a wrong
  one (Audit B decision point 1), so the encoder's identification below is for precision, not for the proof.

**What I do not ask of VIR:** no change to the `Comma`/`Call` node, to the borrow rows of a range call, to `free`'s view, or
to the owner rows; a counted block as a **range for calls** is `heap_array_borrow.c`'s route for `int` (a pointer local passed
to a callee that takes `reads_range(q, n)`/`owns_range(q, n)`), keyed by the VIR type, so character blocks borrow like
`int` blocks [R: `internal/decisions/0065*` "A borrow of the block is no new rule", item 19 loops].

## 4. The string-root lift (item 6 (iii): "the owner of a counted heap block")

Today a pointer local initialized from a counted block has no declared root: `string_shape` reaches
`cx_.str_roots.find(v)`, finds nothing and says "the pointer ... has no declared root (it is not initialized from a named
buffer)" (`encode.cpp:22082-22090`); the brief says "refused naming Part H": **no such text exists in the code** [R: `grep
"Part H" src/backend/encode.cpp` finds only H1's comments]; the notes' line (internal/notes/m4.6.md:158) is a plan, not a
message, so there is no message to delete. The lift is therefore *an addition*:

1. In `initializer()` (`:35015`, "record 0075 item 6 (iv)": `if (StrShape sh {string_shape(x, ...)}; sh.ok)`),
   `string_shape` gains a parameter `bool declaration {false}`; with `declaration` true and `x` (peeled of `ReportAt`)
   being `Kind::Comma` whose `b` is `Kind::Call` of a view in `heap_views_` with `counted` true whose pointee is a
   character VIR type equal to the local's pointee: `ok`, `arg.kind = HeapBlock`, `arg.root = x->b`, `local = nullptr`.
   (At a call's argument `declaration` is false: `strlen(calloc(...))` stays refused as an unnamed buffer, "the argument
   is a loaded or computed pointer, a call's result, ...".) Positive identification: the *VIR shape* (the call of the
   counted view), never the IL.
2. The tie is stored by the existing code (`cx_.str_roots[var] = sh.arg`) for a local with `!owning`, `!is_param_copy`,
   `!ref_to_uninit`, a pointer to a character type, as every tie is. The `p + i`, `&p[i]`, a copy `q = p` of a tied local
   and a step `p++` ride the existing rules (`str_parent`, `note_local_step`, `settle_string_params`): the rows derive
   the ghost from the bound value, so a copy or an offset needs no new code. A tied local that is assigned other than by a
   step, or whose address is taken, is refused at its string call by `settle_string_params` (the existing texts, so
   `free(p); p = NULL;` after a string call refuses that call: fail closed, D-H5).
3. `element_ok` (the callee's character type equals the block's) is the existing test: `strlen(const char *)` accepts a
   `char`/`signed char` block, refuses an `unsigned char` one (D-H6), with the text "the character type of the buffer is
   not the callee's" (a new `why` for this root).
4. The other four existing roots are unchanged. The `uninit` row: a `malloc` block has no values, so a string call over it
   fails the `str_fz` precondition ("the buffer passed as a string is not shown to hold a terminator", `out-of-bounds`)
   unless the proof holds a ground term of a zero cell (a store, a read, a `check`): S61 (c) and (d); a `calloc` block's
   zero line supplies it (the fixture `s61_d_calloc_strlen.vpr`, 3.7 s: **verifies**; `s61_d_malloc_strlen_fail.vpr`: fails,
   as a test twin).

## 5. Every refusal that stays, with its text and home

| Form | Verdict after Part H | Text (position: the call) | Home |
|---|---|---|---|
| `malloc(n)` / `malloc(n * sizeof(int))` into `int *`, `short *` ... | refused | "an allocation whose size is a bare variable or a call: write `n * sizeof(T)` ... (+ a clause: `malloc(n)` counts bytes: a counted block only for a character target)" | M8 (item 16) |
| `malloc(16)`, `malloc(16 * sizeof(char))`, `calloc(16, 1)`, `malloc(0)` | refused (D-H2) | "a constant allocation size other than `sizeof(T)` (a literal count: M8, ...)" | M8 |
| `calloc(n, sizeof(int))` into `int *`, `calloc(m, 4)` | refused | "`calloc` of a count (... the zero line: M8 ...)" amended | M8 (0065 item 16 stays for non-characters) |
| `calloc(n, K)` `K != 1`, character target | refused | T2 | M8 |
| `calloc(n, m)`, `calloc(1, n)`, `calloc(sizeof(char), n)` | refused | T3 | M8 |
| `malloc(w * h)`, `malloc((size_t)(w * h))` (a product count) | refused | "a count that is itself a product ..." | M8 |
| `malloc(sizeof(char) * n)`, `malloc(n * sizeof(int))` into `char *`, `malloc(n * sizeof *p)` | refused | H1's three texts | M8 |
| a count with an effect, a call, a `volatile` read (`malloc(n++)`, `malloc(strlen(s) + 1)`) | refused | "a count with a side effect or a call ... assign it to a local first" | M8 |
| `vlibc_malloc(n)`, `vlibc_calloc(n, 1)` | refused | "... a counted allocation through vlibc's allocator is M8" | M8 |
| `wchar_t *`, `char16_t *`, `char32_t *`, `char8_t *`, `bool *` targets | refused | "a counted allocation of this element type ... M8" (existing; `heap_array_char16.cpp`, `heap_array_wchar.cpp`, `heap_array_bool.c` keep) | M8 |
| `const char *p = malloc(n)` | refused (existing) | "converted to a pointer to a `const` ... object" | S15 |
| the result not converted at once (`void *m = malloc(n)`, a discarded result) | refused (existing) | `heap_call`'s text | M4.7, M8 |
| `char *p; p = malloc(n); strlen(p)` / `p` reassigned (D-H5) | the **allocation** verifies; the **string call** is refused | "cerastes cannot tell which buffer holds this string: the pointer ... has no declared root" | M8 (string) |
| `strlen((char *)calloc(n, 1))` | refused | "... a call's result ..." | M8 |
| an `unsigned char` block as a string (D-H6) | refused | "the character type of the buffer is not the callee's" | M8 |
| a counted block stored into an owner / a structure's `owning char *` | verification failure | `permission`: "owning ... receives the start of an array: an owner holds one object (an owner of an array: M8)" (D-H1) | M8 |
| `realloc` of a character block | refused (existing) | `call_without_contract` | M8 |
| `malloc(n)` for a target that is not a character type (`double *`, `struct S *`) | refused (existing) | existing texts | M8 |

## 6. The F4 flips (each by rule; a pin the rule misses is a stop)

[R: `scan2.py`, `$S/edg-backend-h/scan2.txt`: every test under `tests/` and `doc/` with `malloc`/`calloc` of a character type or
a bare count; it finds nothing beyond the plan's list.]

| File | Today | After | Action |
|---|---|---|---|
| `tests/memory/negative/reject_malloc_count_char.c` | `rejected @ L13` | **verifies** (`(char *)malloc(n * sizeof(char))`, `0 <= n <= 100`, `free`) | retire (`rm`) for positives; its twin `heap_array_fill_read.c` unchanged |
| `heap_array_signed_char.c`, `heap_array_unsigned_char.c` (negative/) | `rejected @ L13` | **verify** | retire; replaced by the `heap_char_*` positives |
| `own_payload_reject_string.c` | `rejected @ L23` | `error permission @ L28` (D-H1) | **STOP: the plan's "keeps its line" cannot hold; orchestrator's decision** |
| `own_payload_char.c` (verified), `own_payload_char_leaks.c` | one-object char block (`malloc(sizeof(char))`) | unchanged | none (they allocate one object: `NotCounted`; their units have no counted atom, so the array-allocated rows stay dead) |
| `heap_array_char16.cpp`, `heap_array_wchar.cpp`, `heap_array_bool.c` | `rejected` | unchanged | none |
| `heap_array_size_bare_int.c`, `reject_malloc_size_variable.c`, `reject_malloc_size_wrong_constant.c`, `reject_malloc_size_zero.c`, `reject_malloc_count_const_four.c`, `heap_array_size_call.c` (`int *` targets), `heap_array_calloc_count_variable.c` | `rejected` | unchanged | none |
| self-test case `h1a_check_char_element` (`src/viper/selftest_cases46.inc:126`) | expects `check_program` refusing a character counted view | accepts it | il-analyst's flip (a lowering-side verdict flip pre-approved as F4) |
| text changes only: `reject_malloc_count_char.c`'s siblings that carry "M4.6" in a `// Pins:` | -- | -- | the test-mutator's wording rule (no `expect:` change) |

No character-target bare `malloc(n)` or `calloc(n, 1)` pin exists today (test-mutator's S1 report, F4); the `int *`
neighbours above are the only pins of those spellings.

## 7. Code sites (all `src/backend/encode.cpp` unless said; line numbers are today's worktree)

1. `counted_size` (`:31534`): the order of section 2; new parameter `an_expr_node_ptr* count_arg`; the deleted
   character refusal at `:31640-31646`; new texts T2, T3.
2. `allocation_view` (`:31739`, the dispatch at `:31791-31801`): `Counted` with a null `*count_arg` -> `counted_allocation`
   (multiply, unchanged); with a non-null one -> `counted_count_allocation`. The `sh.zeroed` struct branch below it is
   unchanged and is not reached for a counted calloc.
3. `counted_count_allocation`: new, next to `counted_allocation` (`:31685`).
4. `heap_view` (`:31352`): the guard, the zero line (the `sh.zeroed` block at `:31405-31440` is skipped for a counted
   view: the zero line rides the atom), `trusted_reason`, `result_init` stays `None` for `calloc` (`sh.result_uninit` is
   already false for it).
5. `string_shape` (`:21990`) + `initializer` (`:35015`): the heap tie of section 4; new `why` text.
6. `heap_call`'s hint line (`:31955`).
7. `internal/encoding.md` (my file): the "Heap arrays of integers" paragraph (`:632-650`) becomes "Heap arrays of integers and
   characters" with the spellings, the bare count, calloc's zero line, the string root; `include/cerastes.h` and
   `src/driver`: no change expected.
8. Not mine: `src/vir/vir.h`, `check.cpp`, `lower.cpp`, `src/viper` (il-analyst-h); the tests (test-mutator); the lint
   (lint-owner); `doc/memory.adoc:2003` (the sentence "elements of a character, pointer or structure type are ...
   refused": the doc owner).

## 8. The tests the test-mutator should write (`tests/memory/heap_char_*.c` and `tests/memory/negative/`)

All `// mode: c23, c++20`; `(char *)` is written explicitly so both modes read one text; positives are `native-ok` where
the program runs natively (bounds `n <= 100`). Invariant 2: a must-fail beside each rule.

**Must-verify (26 as listed; 18 if groups 1 to 4 are one file per spelling with three typed functions, as Part A's tests are):**
1. `heap_char_malloc_bare_{char,signed,unsigned}.c`: `malloc(n)`, a fill loop with an invariant, a read back, `free`.
2. `heap_char_malloc_mul_{char,signed,unsigned}.c`: `n * sizeof(T)`.
3. `heap_char_calloc_n1_{char,signed,unsigned}.c`: `calloc(n, 1)`; `p[0] == 0` and `p[n - 1] == 0`.
4. `heap_char_calloc_nsizeof_{char,signed,unsigned}.c`: `calloc(n, sizeof(T))`.
5. `heap_char_count_types.c`: the count an `int`, a `long long`, a `size_t`, an `unsigned` (the wrappings of section 1);
   `heap_char_count_unbounded.c`: `size_t m` with no bound, `malloc(m * sizeof(char))`, `free` (the product `m * 1` cannot
   overflow).
6. `heap_char_count_sum.c`: `malloc(n + 1)` (D-H3), `0 <= n < 100`.
7. `heap_char_zero_count.c`: `n` may be 0 (the empty block and the NULL branch both end in `free`).
8. `heap_char_calloc_reads_zero.c`: a loop reading every element, each 0 (the zero row's whole range).
9. `heap_char_calloc_empty_string.c`: `strlen(p) == 0` of `calloc(n, 1)`, `1 <= n` (S61 (d)'s 3.7 s shape), `free`.
10. `heap_char_build_string.c`: `malloc(n)`, stores `'a'`, `'b'`, `0`, `strlen(p) == 2`, `free` (the ground term: a store of 0).
11. `heap_char_strcpy_into.c`: a buffer, `strcpy(buf, "abc")`, `strlen(buf) == 3`, `free` (Part V's `<string.h>` contracts).
12. `heap_char_borrow_range.c`: a callee with `reads_range(s, n)` over the block, and one with `owns_range`, then `free`.
13. `heap_char_walk_pointer.c`, `heap_char_fill_loop.c`: 0065 item 19's loop rules with a character element.
14. `heap_char_one_and_n.c`: `malloc(sizeof(char))` (one object) beside a counted block in one unit.
15. `heap_char_uint8.c`: `uint8_t *`, `malloc(n * sizeof(uint8_t))`.
16. `heap_char_memset_zero.c`: `memset(p, 0, n)` of a block, then `strlen(p) == 0` (Part V's `memset` contract).

**Must-fail (10; the category is [I], corrected after the first run with the reason in the header, question 160):**
`heap_char_leak.c` (`leak`), `heap_char_double_free.c` (`lifetime` or `invalid-free`), `heap_char_use_after_free.c`
(`lifetime`), `heap_char_past_end.c` (`p[n]`: `out-of-bounds`), `heap_char_malloc_uninit_read.c` (`uninitialized`),
`heap_char_negative_count.c` (an `int n` with no lower bound: `conversion`), `heap_char_unterminated.c` (`strlen(p)` of a
`malloc` block never zeroed: `out-of-bounds`, "not shown to hold a terminator"), `heap_char_calloc_claim_wrong.c`
(`check(p[0] == 1)` after `calloc`), `heap_char_calloc_string_wrong.c` (`strlen(p) == 1` of a `calloc` block),
`heap_char_string_after_free.c` (a string call after `free(p)`: `permission`); plus the mutation twins the test-mutator
derives (count `n` vs `n + 1` in the claim, the `1` vs `2`).

**Pins (rejections, `negative/`, tag `cerastes-unsupported_expression`, the call's line) (12):** `heap_char_bare_into_short.c`
(`short *p = (short *)malloc(n)`), `heap_char_reject_literal_count.c` (`malloc(16)`), `heap_char_reject_calloc_literal.c`
(`calloc(16, 1)`), `heap_char_reject_calloc_size_two.c` (`calloc(n, 2)`), `heap_char_reject_calloc_size_var.c`
(`calloc(n, m)`), `heap_char_reject_calloc_reversed.c` (`calloc(sizeof(char), n)`), `heap_char_reject_product_count.c`
(`malloc(w * h)`), `heap_char_reject_effect_count.c` (`malloc(n++)`), `heap_char_reject_call_count.c`
(`malloc(strlen(s) + 1)`), `heap_char_reject_vlibc.c` (`vlibc_malloc(n)`, `// mode: c23`),
`heap_char_reject_string_assigned.c` (D-H5: the allocation assigned after the declaration, then a string call: the
string-root text), `heap_char_reject_string_uchar.c` (D-H6).

Plus D-H1's decision (`own_payload_reject_string.c`) and F4's three retirements. About 39 files with the grouping, 47
without; the plan said about 35: the orchestrator picks in go-h.

## 9. The probes I ran (commands, results)

- `. build/env.sh; . $S/frozen/c2/env.sh; $S/frozen/c2/cerastes-fe.sh --c23 --il_display $S/edg-backend-h/probes/m1.c >
  m1.c23.il` and `--c++20 m2.cpp`; `python3 $S/edg-backend-h/iltree.py <listing>`: the trees of section 1 [R].
- `$CERASTES_VERIFY verify b_*.c --std=c23 --cerastes_verify_selftest=silicon_timeout` for 17 spellings (`probes/b_*.c`):
  the baseline verdicts of section 1 [R]; the one-object forms reach Silicon and the hook stops it (exit 3).
- `setsid timeout 200 $CERASTES_VERIFY verify pay_int.c --std=c23 --timeout=150`: `permission` at the store, 8 s
  [R]. Peak one Silicon run; no process left (checked `ps`; the `java`/`z3` I saw belong to another agent's worktree
  `base-wt`).
- Scans: `edg-backend-h-scan.py`, `scan2.py`.
- Not run: any probe of the *new* encoder (nothing is built), any `calloc` zero line in Silicon (the S61 (d) fixtures are
  the il-analyst's), `run_tests.py`, the lint.
