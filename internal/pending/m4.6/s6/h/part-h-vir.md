# Part H, the VIR side (record 0075 item 16): il-analyst-h's design

Marks: [R] read in code or output I produced this session (file:line or the command); [I] inferred. W = the worktree, S = `$W/build/m4.6/s6`.
Nothing under `src/` was edited. **The design is built and measured in a private copy**: `$S/il-analyst-h/proto/` (a copy of `src/vir` and `src/viper` at the
worktree's C2 snapshot, patched, built with `clang++-21`, its own `selftest`). The whole patch against the worktree's `src` is
**`$S/il-analyst-h/part-h-vir.patch`** (883 lines, paths `a/src/...` `b/src/...`, `patch -p1` from `$W`; the code is ready to apply after the go file).
The encoder side is `$S/part-h-encoder.md` (edg-backend-h), read before the last revision of this file; section 1 answers its three NEEDS and its mixed-unit question.

## 0. Outcome

**Built and verified in the prototype; no decision of the owner is needed; two points for the orchestrator (0.2).**

- The VIR change is small: **one defaulted parameter** (`Builder::counted_block_atom(.., bool zero_line = false)`, one `bool` on `Expr`), **one enum value**
  (`StrRoot::HeapBlock`), **three edits in `check.cpp`** (the element rule, the result-marker rule, the root rule), **four in `lower.cpp`** (the zero row, a mode
  guard, the root's `end`, the free view's type name) and **one helper** (`Type::view_name()`). About 70 lines of source, 2 of the checker's rules loosened by
  positive identification, one tightened.
- **Everything else is the `int` block's machinery, keyed by the VIR integer type, reached unchanged** [R: the prototype lowers `malloc`/`calloc` blocks of `signed char` and
  `unsigned char` with loops, `free`, range places, string calls and a mixed unit, and Silicon verifies each positive and fails each twin at its expected row, section 6].
- **Existing programs: nothing changes** [R]: all 4,588 existing lowering cases of the self-test emit **byte-identical** `.vpr` and `.map` (`diff -rq base_out new_out2` lists only the new `hc*`
  and the two `h1a_check_*char*` files), 1,276 rejection cases: 1,275 unchanged, 1 flipped (the F4 case `h1a_check_char_element`).
- **The lint** needs, for a counted `malloc` of a character, **only the two suffixes** `schar`, `uchar` in `ARRAY_VIEW_SUFFIXES` and their C spellings in `ARRAY_VIEW_TYPE_NAMES`
  [R: with that one edit in a scratch copy of `lint_viper.py`, `hc_malloc_*`, `hc_index_at_n`, `hcstr_malloc_*` and the string call over a heap block lint **clean**,
  `$S/il-analyst-h/lint-run-2.txt`, `lint-run-3.txt`]; the **calloc view is the one new pinned text** (section 7).

### 0.1 The answers to edg-backend-h's three NEEDS and the mixed-unit question (details in sections 1 to 3)

1. **The zero line's carrier: agree** (the counted atom), with the exact interface of 2.1. One counter-point: the checker rule is **`zero_line` XOR `ref_to_uninit`**, as they say, and the lowering reads the
   block as `Plain` for a zero-line view (2.2); I did not need `Allocator::Platform`-by-name (the checker cannot see a routine's C name; the lint pins the text by routine).
2. **`array_allocated` keyed by the VIR integer type for 8 bits: agree, no code needed**: `Program::int_type` interns by (bits, signedness) [R: `vir.cpp:755-763`], so `char` and `signed char` are one
   `IntType*` and `unsigned char` another; `counted_alloc_ints_` (a `set<const IntType*>`, `lower.cpp:959`) and `array_allocated` (`lower.cpp:2810`) already work on them
   [R: the prototype's `hc_*` cases]. The **names** are not shared: the type's `name` is whichever spelling first made it, so a reason text built from `Type::str()` would read `char` in one
   program and `signed char` in another; **`Type::view_name()`** (2.5) gives `signed char`/`unsigned char` for every 8-bit integer, and **both `heap_view`'s counted reason text (encode.cpp:31384) and
   the lowering's free-view text use it** (the encoder's change is one call).
3. **`StrRoot::HeapBlock`: agree, with their root** (`root` = the `Call` node of the counted view, not a pointer local): `check_program` identifies it positively (2.4), the lowering reads only
   its kind. The lowering's `end` is `len(block_of(t))` (3.4).
4. **The mixed unit** (a counted character block beside a one-object `char` owner, `own_payload_char.c`'s shape; one function or two): **it verifies, no trap turns the one-object owner into an
   error**, section 5 gives the exact Viper and the evidence (`mixed_int.c`, the real encoder, 26 s; `hcmix_one_and_n*`, Silicon 6 to 7 s).

### 0.2 For the orchestrator

- **A self-test verdict flips (F4, pre-approved by the plan)**: `h1a_check_char_element` (`selftest_cases46.inc:126`) expected `check_program` to refuse a counted view of `unsigned char`; it now accepts it, so the
  case becomes a lowering case (`lc`, verified) and a sibling `h1a_check_signed_char_element` is added. Every other `h1a_*` text keeps its prefix, so no other case changes. This is the only verdict
  change; per rule 2 it is reported here and done only after the go file.
- **The calloc view's `result_init` is `None`** (not `ref_to_uninit`): the cells are initialized, so a counted `calloc` result needs no marker, `--strict-init` treats it as it treats a one-object `calloc` (no new
  restriction), and `check.cpp` refuses the marker on a zero-line view. (My first prototype used `ref_to_uninit` for both; I changed it after reading edg-backend-h's note and re-ran everything.)

## 1. What the encoder hands VIR (the interface; agreed with `part-h-encoder.md` sections 3 and 4)

| Spelling | The call the encoder builds | The view (a bodiless, trusted, platform-allocator function) |
|---|---|---|
| `malloc(n)`, `malloc(n * sizeof(T))`, `T` a character type | `comma(checked, call(view, {count}))`, `count` an integer node (type = the view's `n`) | `Ptr(T) malloc(n: <int>)`, `requires 0 <= n`, `ensures r == NULL \|\| owns_block(r, n)` (counted atom, `zero_line` false), `result_init = RefToUninit`, `allocator = Platform`, `trusted_reason` ending `; typed view: an array of <T.view_name()> ...` |
| `calloc(n, 1)`, `calloc(n, sizeof(T))` | the same | `Ptr(T) calloc(n: <int>)`, `requires 0 <= n`, `ensures r == NULL \|\| owns_block(r, n, zeroed)` (counted atom, **`zero_line` true**), **`result_init = None`**, `allocator = Platform` |
| `free(p)`, `p` a `T *` | unchanged | the whole-block free view of `T` (record 0065 item 17), chosen by the lowering because `T` is array-allocated in the unit |
| a string call on such a pointer | `call(callee, args, loc, {StrArg{param, StrRoot::HeapBlock, root}})`, `root` = **the `Call` node of the counted view** (the second operand of the allocation's `comma`) | the callee is any function with a string atom on a parameter of the block's character type |

- `T` is an 8-bit integer type that is not an enumeration (`char`, `signed char`, `unsigned char`; VIR has no `bool` integer, `Kind::Bool` is refused). `char8_t` cannot be told from `unsigned char` in VIR: the encoder refuses it by C type
  (`heap_array_char16.cpp`, `_wchar.cpp` keep their pins), and the checker's backstop would accept it harmlessly (same cell).
- The one-object views (`malloc(sizeof(char))`, `calloc(1, sizeof(char))`) are unchanged.
- **Nothing about the count, the product or its overflow is VIR's**: the encoder emits `comma(checked, call)` with the rows of record 0022 in `checked`, as for `int`.

## 2. The VIR changes (all in `part-h-vir.patch`; line numbers are the worktree's today)

### 2.1 `vir.h` / `vir.cpp`

- `Expr::zero_line` (`vir.h:737`, next to `vlibc_block`): "OwnsBlock with a count `b` only: calloc's counted view. The block's `Uninit` lines, then ONE quantified zero line over `[0, n)`: every cell's flag set and its value 0."
- `Builder::counted_block_atom(ptr, count, loc, bool zero_line = false)` (`vir.h:1913`, `vir.cpp:1086`): sets the field; `c_text` unchanged. (edg-backend-h's `zeroed` is this parameter; the field name is mine and nothing of theirs depends on it.)
- `StrRoot::HeapBlock` (`vir.h:474-481`, last enum value; the comment block above the enum gains its line).
- `Type::view_name()` (`vir.h:195`, `vir.cpp:10`): `signed char` / `unsigned char` for an 8-bit non-enumeration integer, `str()` otherwise.

### 2.2 `lower.cpp`

1. `block_conj(.., bool with_live = true, bool zero_line = false)` (`:9167`): in the counted path (after the three range rows, before `return r`, `:9195`) one more conjunct
   `block_forall(p, hi, slot -> cell_flag(slot, et) && cell_value(slot, et) == 0)`: **the last conjunct of the second `ensures`** (text in 3.2). `block_atom` passes `e.zero_line` (`:9412`).
2. `block_atom`'s guard "a counted view's block is in `Uninit` mode" (`:9372`) accepts `Plain` for a zero-line atom (the counted path never reads the mode: a counted block states no flag rows, the zero line states them all).
3. `str_block` (`:17935`): `else if (sa->kind == StrRoot::HeapBlock)`: `end = len(block_of(t))`, `t` the bound argument (3.4); an internal error if the root is not a `Call`.
4. The whole-block free view's reason text (`:33225`) uses `view_name()`.

No other site reads a counted atom (the readers table of record 0065 item 17 is unchanged: a counted atom stands only in the `ensures` of a bodiless view; `block_atom` raises an internal error for a counted atom at a call or a return, `:9340`).

### 2.3 `check.cpp` (`counted_block_rule`, `:3673`, and two neighbours)

- **Element** (`:3715`): `bits == 8 || 16 || 32 || 64`, `!is_enum`; a character, `bool`, an enumeration, a 128-bit integer, a pointer, a structure other than these stay refused. The text keeps its **prefix**
  ("is of a pointer to something other than `short`, `int`, `long`") so the five `h1a_check_*_element` cases that expect it keep passing; it now reads "... `long long`, a character type (`char`, `signed char`, `unsigned char`) or their unsigned forms (`bool`, an enumeration, a floating type, a pointer: M4.8; a structure: M8)".
- **Result marker** (`:3695`): `a.zero_line ? f.result_init != None : f.result_init != RefToUninit` is the refusal (texts: "is a zero-filling view (calloc's) whose result is `ref_to_uninit`" and "is in a view whose result is not `ref_to_uninit`"; the old "(a counted `calloc` is M8)" is removed).
- **`zero_line` only on a counted `owns_block`** (`:6640`, the atom's expression check): "the zero-fill mark on a permission atom that is not a counted `owns_block` (record 0075 item 16)". All the other conditions of the counted rule (ensures, result, bodiless, trusted, platform, one integer parameter that is the count, one clause, one atom) apply to a zero-line view unchanged.

### 2.4 `check.cpp`: the root (`string_call_rules`, new `case StrRoot::HeapBlock`, `:9529`)

The root is accepted iff it is a `Call` of a function that is **bodiless, trusted, `Allocator::Platform`, returns exactly the callee's parameter type, and whose `ensures` holds a counted block atom on the result**, and the pointee is an 8-bit non-enumeration integer.
Otherwise: "a string argument whose root is not the call of a counted allocation view of the callee's character type (record 0075 items 6 (iii), 16)". It does **not** depend on the argument's shape (`p`, `p + i`, `&p[i]`, a copy: any pointer of the callee's type, as for `Array`).
**Soundness does not rest on the identification** (Audit B decision point 1, record 0075 item 6 "As built"): the lowering derives the ghost from the bound pointer and checks every row of the callee's atom with it; the new `end = len(block_of(t))` is a true fact about *any* block, so
a mis-identified root can only make a correct program fail (a marked wildcard-read row over `[offset_of(t), len(block_of(t)))`, then `str_fz`'s own precondition). [R: `hcstr_calloc_freed`, `_offset_end`, `_overwritten`, `hcstr_malloc_no_terminator` fail at those rows.]

### 2.5 The reason texts

The encoder's counted reason (`encode.cpp:31384`) and the lowering's free text both spell the element with `view_name()`. The lint pins them (section 7).

## 3. The exact Viper of each spelling (from `$S/il-analyst-h/proto/new_out2/`; `signed char`, `n` an `int` formal as in the self-test, `size_t` for the encoder's counts)

### 3.1 The counted view with a character field (`hc_malloc_schar_roundtrip.vpr`, `method f_malloc__<k>`)

Text for `int` with `v_int`/`d_int`/`-2147483648..2147483647` replaced by `v_schar`/`d_schar`/`(-128)..127` (`v_uchar`/`d_uchar`/`0..255` for `unsigned char`): after `(offset_of(res) == 0)`, the token, the liveness, `len(block_of(res)) == p_n__0`, then three
`forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> ...` rows: `acc(loc(block_of(res), k).v_schar)`, `acc(...d_schar)` and `(loc(block_of(res), k).d_schar ==> (((-128) <= loc(block_of(res), k).v_schar) && (loc(block_of(res), k).v_schar <= 127)))`. No flag row, no value row.

### 3.2 `calloc`: the zero row's text and place (`hc_calloc_zero_read.vpr`)

```
method f_calloc__0(p_n__0: Int) returns (res: Ref)
  requires ((-2147483648) <= p_n__0) && (p_n__0 <= 2147483647)          // the count formal's own range (size_t's in the encoder's)
  requires 0 <= p_n__0
  ensures (res == null) || (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))
  ensures (!(res == null)) ==> ( <the malloc view's block part of 3.1, unchanged> && (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_schar && (loc(block_of(res), k).v_schar == 0))) )
  decreases _
```
The zero row is **the last conjunct of the second `ensures`, one `forall`, the trigger `loc(block_of(res), k)`, the body `flag && value == 0`**. It has the same text as S61 (d)'s third row (`internal/pending/m4.6/s1/s61/fixtures/s61_d_calloc_strlen.vpr`), moved inside the implication. It is under `res != null` (a failed `calloc` promises nothing) and
vacuous for `n == 0`. The `__wf` method is unchanged (the zero row is not a pure fact). No `inhale`, no new Viper construct.

### 3.3 `free`, loops, range places, borrows: no new text

`free`'s view is the whole-block view of record 0065 item 17 with `v_schar`/`d_schar` (`hc_malloc_schar_roundtrip.vpr:42`, its tag `...the whole block of `signed char` elements, every element owned (decision 0065 item 17)`); the loop place, the marked range rows
and the loop invariant conjuncts are the `int` block's with the character field [R: `hc_calloc_loop_zero.vpr`]. A counted block as a range for a call is `heap_array_borrow.c`'s route (record 0065, "A borrow of the block is no new rule") [I: not exercised in the prototype; the
rows are keyed by the field only].

### 3.4 A string argument over the block (`hcstr_calloc_strlen.vpr:168-170`)

```
  t__2 := v_p__1
  assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < len(block_of(t__2)))) ==> acc(loc(block_of(t__2), k).v_schar, wildcard)
  t__1 := str_fz_schar(block_of(t__2), offset_of(t__2), len(block_of(t__2))) - offset_of(t__2)      // map id application.precondition (out-of-bounds): the terminator row
```
then the callee's atom rows exhaled with the ghost `t__1` (unchanged). `str_fz_schar` (or `_uchar`) is printed because a case (iii) call stands in the program (record 0075 item 7). For a `p + 1` argument (`hcstr_calloc_offset`) `t__2` is the bound `p + 1`. The marked wildcard row
is `permission` ("searches `p` for the terminator ... without holding every element up to the end of its buffer"); `str_fz`'s precondition is `application.precondition`, `out-of-bounds` ("the buffer passed as a string is not shown to hold a terminator").

## 4. What `calloc`'s zero line means and why it is sound

C23 7.24.3.2: a non-null result points to space for `n` objects of the element, "initialized to all bits zero". For an integer type whose representation has no padding (`char`, `signed char`, `unsigned char`) all-bits-zero is the value 0 (6.2.6.2),
so each cell's value is 0 **and holds a value** (the flag). The row is under `res != null` and states nothing about `res == null` (a trusted view's postcondition). A count of 0 gives no cell. The row is a **consequence** of the C text, not a design choice; no Viper construct but the
existing `forall`/`acc` is used. The same row for a `short`, `int` or `long` element is **not built** (record 0075 item 16 lifts the `char` row only; `calloc(n, sizeof(int))` stays M8, `heap_view`'s guard keeps it an internal error).

## 5. The mixed unit: a counted character block beside a one-object `char` owner

**Rule (record 0065 item 17, "array-allocated", [R: `lower.cpp:2810`]):** `char` is array-allocated **unit-wide** as soon as one counted view of 8-bit signed type exists in the unit, called or not. Then, for `char`: (a) every `free` of a `char *` is the whole-block view (`f_free__<k>`, rows over `[0, len(block_of(p)))`);
(b) every pointer local of `char *` that holds a block's token takes the length-generic loop place; (c) `len == 1`, which a one-object view states, becomes a **user row** at the four places record 0065 lists (a call of an uncounted `owns_block` callee, a return under an uncounted `ensures`, an owner's value rows, a written site of a loop). **The one-object view itself is unchanged** (its own function, `ensures r == NULL || owns_block(r)` with `len(block_of(res)) == 1`): the view cache is keyed by (routine, pointee, counted), so both views stand.

**Verdict.** A one-object `char` owner in such a unit **verifies**: its value rows' `len == 1` is stated by the one-object view, so the user row is provable; an owner that receives a **counted** block (or any block with `len` not known to be 1) fails `permission` ("owning ... receives the start of an array: an owner holds one object (an owner of an array: M8)"), the
row D-H1 of the encoder design relies on. Traps T5 (`loop_token_exemption` has no offset conjunct) and T7 (`flag_follows` returns no conjunct for an array-allocated pointee) only **drop conjuncts that can add a false alarm**, never one that turns a correct program into an error by rule; no correct program I ran failed.

**Evidence.**
- *The real encoder, `int` (the machinery is keyed by the VIR type, so `int` is `char`'s twin)*: `$S/il-analyst-h/probes/mixed/mixed_int.c` = `tests/memory/own_payload_int.c` (struct with `CERASTES_OWNING int *val`, `cell_push`, `cell_dispose` with its loop invariant) **plus** `bulk(n)` (`malloc(n * sizeof(int))`, `q[0] = 4`, `free(q)`) and `mixed(n, rest)` (a counted block **and** `cell_push` / `cell_dispose` in one function) →
  `mixed_int.c: verified (4 functions ...)`, 26 s under load ~30 (`frozen/c2` binary, `--keep-vpr=.../mixed_int.vpr`). Its Viper has the one-object view `f_malloc__7` (`typed view: one int (4 bytes)`), the counted view `f_malloc__10`, the whole-block `f_free__8`, and at the owner store the user row
  `if (!((v_n__3 != null) ==> (len(block_of(v_n__3)) == 1))) { ... }` (`mixed_int.vpr:97`) [R].
- *VIR, `char`*: `hcmix_one_and_n` (one function: `q = malloc1(); p = malloc_n(n); *q = 3; p[0] = 4; check; free(q); free(p)`) and `hcmix_one_and_n_two_functions` (`one` and `many` in one unit) both verify (Silicon 6 to 7 s).
- *No counted atom in the unit*: `array_allocated` is empty, the unit's Viper is byte for byte today's (own_payload_char.c and `_leaks.c` keep their Viper) [R: the 4,588 byte-identical files].
- Audit H should read: (1) the owner value rows for `char`; (2) a `char *` **parameter** `requires owns_block(q)` (uncounted) called with a one-object block (proves `len == 1`) and with a counted block (`permission`, "passes `p`, which may be an array of objects"); (3) a loop over a `char *` that is a pointer into a *local array* in a unit with a counted block (the place is on only where the function holds the block's token). I did not run (2) and (3) for `char`: [I] they are the `int` cases `heap_array_one_and_n.c` and the loop-place cases, keyed by the field.

## 6. Self-test cases (prototype `selftest_cases70.inc`, the F4 flip in `selftest_cases46.inc`; Silicon, one run at a time, `-numberOfParallelVerifiers 4`)

New lowering cases (29, `lc`): `hc_malloc_{schar,uchar}_roundtrip`, `hc_calloc_{schar,uchar}_roundtrip`, `hc_calloc_zero_read`, `hc_calloc_uchar_zero_read`, `hc_calloc_loop_zero`, twins `hc_malloc_read_before_write` (uninitialized), `hc_calloc_wrong_value` (check), `hc_malloc_loop_no_zero`, `hc_index_at_n` (out-of-bounds), `hc_use_after_free` (lifetime), `hc_leak`, `hc_free_interior`, `hc_double_free`;
`hcstr_calloc_strlen`, `_uchar`, `_wrong`, `_vacuity`, `hcstr_malloc_no_terminator`, `_terminated`, `_built`, `_built_wrong`, `hcstr_calloc_overwritten`, `_offset`, `_offset_end`, `_freed`; `hcmix_one_and_n`, `hcmix_one_and_n_two_functions`. The flip: `h1a_check_char_element` (`unsigned char`, now `lc`, verifies) and new `h1a_check_signed_char_element`.
New rejection cases (6, `rc`): `hcrej_zero_line_with_uninit_result`, `_zero_line_without_count`, `_zero_line_on_range_atom`, `hcrej_heapblock_root_not_a_call`, `_root_other_type` (a counted view of `unsigned char` for a `char` callee), `_one_object_view`. Totals: 4,619 lowering cases (4,588 + 29 + 2), 1,281 rejection cases (1,276 - 1 + 6), **0 problems**.

**Silicon verdicts [R: `$S/il-analyst-h/silicon-all.txt`, `silicon-pos-1.txt`]: every `lc` that must verify verifies (rc 0); every twin fails with its first error on exactly the line the case's `// expect:` names (15 of 15 checked by script).** Times of the positives: 5.4 to 8.7 s in the first run (a lighter load; calloc then still carried the `ref_to_uninit` marker), 6 to 14 s in the final run on the loaded machine (load 15 to 35); S61 (d)'s hand-written `calloc(n, 1)` + `strlen` + `free` was 3.7 s.
The slowest is the loop case (`hc_calloc_loop_zero` 8.7 s, then 13.9 s). No case needed `--exhaleMode` or a timeout.

## 7. For the lint-owner: the rows (`scripts/lint_viper.py`, `scripts/test_lint_viper.py`)

Run on the prototype's files with a scratch copy of the lint and **only** `ARRAY_VIEW_SUFFIXES += ("schar", "uchar")` and `ARRAY_VIEW_TYPE_NAMES["schar"] = {"signed char", "char"}`, `["uchar"] = {"unsigned char"}` (`:4833`, `:4837`): every counted-**malloc** file lints clean
(`hc_malloc_schar_roundtrip`, `hc_malloc_uchar_roundtrip`, `hc_malloc_loop_no_zero`, `hc_index_at_n`, `hcstr_malloc_terminated`, `_built`, `_no_terminator`: `lint-run-3.txt`). Without the edit the refusals are exactly the suffix test (`:4921`) in `array_view_problem`, the marked-row-over-the-whole-block rule ("`T` one of short, ushort, ...", record 0065 item 17) and the quantified-row shapes
that read `ARRAY_VIEW_SUFFIXES` (`:14554`, `:14591`, `:14624`, `:14636`) [R: `lint-run-1.txt`]. The rows the lint-owner must identify:

1. **Suffixes**: add `schar`, `uchar` to `ARRAY_VIEW_SUFFIXES`; `VIEW_INT_RANGES` already has them. `test_lint_viper.py:21029-21038` ("a character type is M4.6's") flips for these two suffixes only; `:21040-21045` and `:21308` (an `int` block named `char`) keep refusing.
2. **The whole-block `free` tag's type name** is `Type::view_name()`: exactly `signed char` or `unsigned char` (not `char`); accept `char` as well only if the encoder's text is left on `str()` (my recommendation: `view_name()` in both, and the lint accepts the two names).
3. **The counted `calloc` view (new pinned text)**: `method f_calloc__<n>(p_n__0: Int) returns (res: Ref)`; the same two `requires` as `malloc`'s counted view; `ensures` 1 = the pointer's well-formedness; `ensures` 2 = `!(res == null) ==> (` the pinned block part of `_array_view_rows` **followed by exactly one more conjunct, the zero row of 3.2**, `forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_<T> && (loc(block_of(res), k).v_<T> == 0))`, `)`; `decreases _`; the tag `vlibc: calloc ...; typed view: an array of <T> ...` (the encoder's text).
   **No other `calloc` form changes**: the one-cell `calloc` view (flags set, `res.v_T == 0`) keeps its rule; a `calloc` view of a non-character counted type stays refused (the encoder cannot build it).
   `array_view_candidate` (`:4859`) currently reads `malloc` only for the counted header: it must read `calloc` with `p_n__0` too. `view_problem`'s mutation battery gains: a missing zero row, `d` without `v == 0`, `v == 1`, the range `k < p_n__0 + 1`, the zero row under `||`, a second zero row.
4. **The string call over a heap block** is today's `str_fz` rows with `end = len(block_of(T))` (3.4). The lint accepted them in the prototype with no change; **check whether the rule that pins the marked wildcard row's end and `str_fz`'s third argument accepts only the three known ends** (array count, range count, literal extent): if it pins by shape, `len(block_of(T))` must be a fourth, and a mutation of the end (`len(block_of(T)) + 1`, `offset_of`) must be refused.
5. **No new lint row** for the counted atom's zero line outside the view (it exists nowhere else), for `StrRoot::HeapBlock` (it has no Viper of its own), for the loop place or the free rows (they are the `int` family's).

## 8. What changes for existing programs: nothing

[R] `diff -rq` of the 4,588 lowering outputs (`.vpr` and `.map`) of the unpatched copy and the patched one: no existing file differs (only the new `hc*`, `h1a_check_char_element`, `h1a_check_signed_char_element`). Every new row is printed only for a program with a counted character block (`zero_line` is false for every atom that exists today; `array_allocated(char)` is false without one;
`StrRoot::HeapBlock` is built by no code today). The encoder's own proof (regenerate all of `tests/` and compare) is edg-backend-h's and the orchestrator's: the encoder change decides it.

## 9. Risks and open points

- **Prototype, not the tree**: the prototype is the worktree's C2 `src/vir` + `src/viper`; the patch applies to Commit 6's tree if Commit 6 does not touch the same lines (`selftest.cpp` gains an `#include` and a call line; `selftest_cases69.inc` is C2's).
- **`--strict-init` and a counted calloc**: with `result_init = None` it behaves as a one-object `calloc` [I: not run: the strict-init modes are the encoder's].
- **Count types**: the prototype cases use an `int` count and a `size_t` count (`hc_*` and `hcmix_*` an `int` count, `hcstr_*` an `unsigned long`); both verify.
- **`char8_t`/`uint8_t`** are accepted by the checker's backstop (same VIR type as `unsigned char`); the encoder's C-type refusal is the rule. `uint8_t *p = malloc(n)` is an `unsigned char` block (sound).
- **Unit-wide array-allocation of `char`**: a unit with one counted `char` block puts every `char *` holder of the unit on the length-generic places, which can add false alarms to unrelated correct programs in that unit (fail closed) [I: no instance found; Audit H item (3) of section 5].
- **Machine**: my share was 1 verifier run; the load of the machine was 15 to 35 throughout (others' runs).

## 10. Commands and files (all under `$S/il-analyst-h/`)

`proto/` (the build: `make -j3`; `proto/selftest <dir>` emits the cases), `part-h-vir.patch`, `runsil.sh` (one Silicon run, `setsid timeout 420`, 4 provers), `silicon-pos-1.txt`, `silicon-pos-2.txt`, `silicon-all.txt`, `lint-run-1.txt` to `lint-run-3.txt`, `lintcopy/` (a scratch copy of `scripts/` with the two suffixes added), `probes/` (`int/fill.c`+`.vpr` the counted `int` view's Viper; `calloc/` the one-cell calloc view; `mixed/mixed_int.c` and `.vpr`).
