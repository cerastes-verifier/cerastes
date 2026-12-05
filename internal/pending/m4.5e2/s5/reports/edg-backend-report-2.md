# edg-backend report 2 (H1's encoder change as a patch; NOT applied; HEAD 13720dfe)

## Result in one paragraph
`src/backend/encode.cpp` in the tree is untouched (md5 `c1efb9dc85a60b99df08bce67eef87b5`, same as the scratch copy's start).
The change is written in `build/m4.5e2/s5/edg/encode.cpp` (md5 `c9b214a9bf8bdb19147fade56531289b`, formatted with the pinned
clang-format 23.1.3 and `src/.clang-format`, byte-clean under it), syntax-checked clean with the project's own flags and
`-Wall -Wextra -Werror`, and cut as `build/m4.5e2/s5/edg/h1-encode.patch` (45,420 bytes, 712 lines, 35 hunks; apply with
`patch -p1 < build/m4.5e2/s5/edg/h1-encode.patch` from the worktree root, or `git apply`; headers are `a/src/backend/encode.cpp` and
`b/src/backend/encode.cpp`). I applied it to a throwaway copy of HEAD's file: `patch -p1 --dry-run` clean, the result's md5 equals the
scratch copy's. Nothing was built or run beyond the front-end probe and the syntax check below.

## Commands I ran and results
- `cp src/backend/encode.cpp build/m4.5e2/s5/edg/encode.cpp`; md5 recorded (above).
- Read: record 0065 (the "Decided before the code (session 5)" paragraph, items 1, 16 to 19), `h1-design-edg.md`, `h1-design-il.md`
  section 1, encode.cpp around `allocation_view`, `heap_view`, `heap_call`, `finish`, `binary_arith`, `first_effect`, `spec_block_atom`,
  `invariant_block_atom`, every `M4.5e2` occurrence.
- Front-end probe (ran, under `flock build/m4.5e2/s5/run.lock`, `internal/pending/m4.5e2/s1/p86/il.sh`, trees read with `ex.py`):
  `build/m4.5e2/s5/edg/probe/p1.c` (both modes, rc 0, no errors). It showed what the design note did not cover:
  - `unsigned long long n` / `long long n`: EDG types the product in `unsigned long long` and wraps it in a generated cast to `size_t`:
    `cast(multiply(var ull, const[8ULL]){ull}){size_t:g}`. My recognizer peels generated conversions on the argument, and the encoder
    looks through `ReportAt`/`Convert` nodes of the encoded product to find the `Mul` (the VIR types of both are one 64-bit unsigned
    IntType, record 0032; the code requires the Mul's type, its left operand's type and the whole argument's type to be equal, else it
    rejects at the call line, fail closed).
  - `n * n * sizeof(int)` is `multiply(cast(multiply(n, n){int}){ulong:g}, const 4UL)`: a count `n*n`, ACCEPTED (the design note's table row 4 listed
    `n * m * sizeof(int)` as refused; the recognizer rule "any integer expression" accepts it, and I kept the rule; the product in `int` draws
    its `overflow` row under record 0022).
  - `wchar_t` in C is `int`: `(wchar_t *)malloc(n * sizeof(wchar_t))` is the accepted `int` form in C.
- Volatile probe (ran, under the lock, `build/cerastes verify ... --std=c23`): `int f(volatile int vn)`, a `volatile int` global and
  `int f(volatile int *q)` are each refused WHERE DECLARED with `cerastes-unsupported_type` (decision 0010 item 2; the pointer one
  "a pointer to a volatile or _Atomic object"). So a `volatile` count never reaches the allocation today; the new `reads_volatile` walk
  and its own text are a backstop that no program reaches, and the pinned test for "a volatile count" will see the EARLIER rejection
  (category `unsupported_type`, line of the declaration), not the malloc line. Gate effect: the soundness condition holds either way.
- Syntax check: `build/m4.5e2/s5/edg/syntax.sh` (encode.cpp's command from `build/cmake/compile_commands.json`, my path, `-fsyntax-only`,
  `-Wall -Wextra -Werror`, include paths kept; `-iquote` not needed): exit 0, no output, 3 to 5 s. A deliberately broken copy gave
  `error: expected expression` (so the check does compile the file). `Builder::counted_block_atom` exists in the tree now
  (`src/vir/vir.h:1501`, il-analyst's step A); I used the real one, no stand-in.
- Formatting: `clang-format` over the scratch copy changed only my lines (HEAD's file is clean under it).

## Functions changed (one line each) in `src/backend/encode.cpp`
- `struct HeapView`: gains `bool counted` (trap T3: the cache key is (routine, pointee, counted)).
- `heap_view(r, sh, pointee, edg_pointee, const vir::Type* count_type = nullptr)`: counted when `count_type` is set; `internal_error` unless the
  shape is the platform `malloc` of an integer pointee with an integer count; the cache search includes `counted` (and an internal error if a counted view is
  reached with another count type); the counted view has one parameter `n` (the count's type), `requires 0 <= n` (`Le(0, n)`), `result_init` RefToUninit
  (as `sh.result_uninit` gives it), `ensures r == NULL || owns_block(r, n)` via `Builder::counted_block_atom(result, formal n)`, and the reason text
  "; typed view: an array of T (N bytes each), a count n of them, decisions 0047 and 0065 item 16" (the one-object text is byte for byte as before).
  The two existing callers (`allocation_view`'s one-object path, `heap_call`) pass nothing; `free`'s view is unchanged.
- NEW `enum class CountedSize {NotCounted, Counted, Refused}`, NEW `folded_sizeof(node)` (a folded constant whose original is `enk_sizeof`),
  NEW `reads_volatile(node)` (a `volatile`/`_Atomic` qualifier on any node of the count's tree).
- NEW `counted_size(call, ops, name, pt, sh)`: the recognizer and the refusals (below). It runs in `allocation_view` after `to` is known and before the
  loop that encodes `ops[i]`; constant sizes return `NotCounted` and take today's path untouched.
- NEW `counted_allocation(cast, call, r, sh, pt, pointee, size_arg)`: encodes the argument as written through `expr()` (the product and its conversion, with
  record 0022's rows, T9), finds the `Mul` under `ReportAt`/`Convert`, takes its left operand as the count (the SAME node, so the view's argument is the value the
  size was computed from; T4), builds `heap_view(..., &count->type)` and returns `b_.comma(product, b_.call(view, {count}))` (the product's rows, then the view).
- NEW `allocation_context_ok(v, cast, call, name)`: the `--strict-init` / `--strict-owner` checks that were inline in `allocation_view`, factored out and shared
  by both paths (behaviour-neutral for the one-object path: same conditions, same order).
- `allocation_view`: calls `counted_size` first; the not-a-constant text and the product-mismatch text re-pointed (below); uses `allocation_context_ok`.
- `heap_call`: the "not converted directly" text now also names `(T *)malloc(n * sizeof(T))` (not for `calloc` or `vlibc_`).
- NEW `block_atom_place_text(root, steps)` (static): item 18's refusal texts by the place's root and steps; used by `spec_block_atom` and
  `invariant_block_atom` in their "something that is not ..." refusal; the rest of those texts re-pointed.
- Re-pointed only (strings and comments, no behaviour): `describe_operation` (3), `pointer_arithmetic_refusal` (closed arm), the L13396/13397 ordering text,
  `apply`-argument arms (8825, 8847, 8961, 8963), 16677/16678, 20201, `invariant_atom` (15180), and 13 comments (5655, 8730, 11083, 13720, 13864,
  15886, 16017, 16053, 16375, 16469, 17831, 18304). After the patch `grep M4.5e2 src/backend/encode.cpp` finds none.

## What `counted_size` accepts and refuses (all refusals `Diag::unsupported_expression` at the allocation call's C line, `call->position`)
Accepted: `malloc` (platform; `size_params.size() == 1`, not zeroed) whose argument, with generated conversions peeled, is `multiply(count, K)`, `K` a folded
constant whose original expression is `sizeof(type)` of a type `f_identical_types` (typedefs skipped, top-level qualifiers ignored) to the cast's pointee; the
pointee a `tk_integer` that is not `bool`, an enumeration, `wchar_t`/`char8_t`/`char16_t`/`char32_t` (the flags), a character kind (`ik_char`,
`ik_signed_char`, `ik_unsigned_char`) or outside `ik_short .. ik_unsigned_long_long`; the count's tree has no assignment, increment, decrement or call
(`first_effect`, the same walker the file uses) and no `volatile`/`_Atomic`-typed node; the count is not a constant (an unfolded one is refused).
A written `(size_t)n` count is accepted.

### Message texts (old and new; the five pins keep category and line)
New refusals in `counted_size` (no old text: these sizes were all "not a constant" before, text below):
- bare variable or a call: "an allocation whose size is a bare variable or a call: write `n * sizeof(T)` for the pointer's type `T` (decision 0065 item 1; the other spellings of an allocation size: M8)" (the pin reject_malloc_size_variable)
- other non-product (sum, `n * 4`, `n * sizeof(int) * 2`, no `sizeof`): "an allocation size that is not `count * sizeof(T)` for the pointer's type (...) (decision 0065 item 1; ...: M8)"
- `sizeof(int) * n`: "a count written after `sizeof(T)`: write `n * sizeof(T)` ... M8"
- `n * sizeof *p`, `n * sizeof(*p)`: "`sizeof` of an expression as the element size (`n * sizeof *p`): write `sizeof(T)` with `T` the pointer's type ... M8"
- `sizeof(U)` of another type (also `long long` for a `long *`): "the element size `sizeof(U)` is not that of the pointer's type `T`: write `n * sizeof(T)` ... M8"
- unfolded constant count: "an allocation of a constant number of elements that the front end did not fold (a literal count: M8, decision 0065 item 1)" (defensive)
- `vlibc_malloc` of a count: "`vlibc_malloc` of a count: a counted allocation through vlibc's allocator is M8 (decision 0065 item 1); the counted spelling is `(T *)malloc(n * sizeof(T))`"
- `calloc(n, sizeof(T))` (a non-constant size argument): "`calloc` of a count (the zero line of a counted block: M8, decision 0065 item 1); the counted spelling is `(T *)malloc(n * sizeof(T))`, whose block holds indeterminate values"
- char (`char`, `signed char`, `unsigned char`): "a counted allocation of a character type (`malloc(n * sizeof(char))`: M4.6, decision 0065 item 1)"
- pointer: "a counted allocation of pointers (a heap array of owning pointers: M4.8, decision 0065 item 1)"
- structure/class: "a counted allocation of structures (M8, decision 0065 items 1 and 20; one with an array member, an `owning` member or a marked member: M4.8)"
- `bool`, enum, wide characters, float, union, other: "a counted allocation of this element type (`bool`, an enumeration, a wide character type, a floating-point type, a union: M8, decision 0065 item 1); the element type is `short`, `int`, `long`, `long long` or an unsigned form"
- `__int128`, `_BitInt`: "a counted allocation of this integer type (`__int128`, `_BitInt`: M8, ...)"
- effect or call in the count: "a count with a side effect or a call (it is read twice, once by the size and once by the block's length): assign it to a local first (decision 0065 item 1)"
- volatile count: "a `volatile` count (it is read twice ... a `volatile` read may give two values): read it into a local first (decision 0065 item 1)" (unreachable today, see the volatile probe)
- a product the encoder cannot read in one type (after encoding): "an allocation size whose product `count * sizeof(T)` this version cannot read in one type (decision 0065 item 1)" (fail-closed backstop)

Changed existing texts (old to new):
- not a constant (now only a call whose argument count mismatches the declaration): "an allocation whose size is not a constant (`n * sizeof(T)`, a variable): `malloc` is supported for one object, `sizeof(T)` bytes, until M4.5e2 (decision 0047 item 2)" to "an allocation whose size is not a constant or `n * sizeof(T)`: `malloc` is supported for one object, `sizeof(T)` bytes, or `n` of them (decision 0065 item 1; other sizes: M8)"
- constant size other than `sizeof(T)` (pins malloc(8), malloc(0), 2*sizeof(int)): "an allocation of 8 bytes converted to a pointer to `int` (4 bytes): only `sizeof(T)` bytes for a `T *` is supported until M4.5e2 (decision 0047 item 2)" to "a constant allocation size other than `sizeof(T)` (a literal count: M8, decision 0065 item 1; a count in a variable: write `n * sizeof(T)`): 8 bytes converted to a pointer to `int` (4 bytes)"; for `calloc` (the pin calloc(2, sizeof(int))): "`calloc` of a count (the zero line of a counted block: M8, decision 0065 item 1): 8 bytes converted ..."
- `heap_call` "not converted directly": "...write `(T *)malloc(sizeof(T))` (decision 0047 item 11; `void *` objects: M4.7, M8)" to "...write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (decisions 0047 item 11 and 0065 item 1; `void *` objects: M4.7, M8)"
- ordering of pointers (LIVE arm, where no position builds it): "...a `pure` function's body or an expression the compiler folded to a constant (M4.5e2, Part C, decision 0065 item 7)" to "an ordering comparison of pointers in a `pure` function's body, in a function a quantifier names or in a `pure` function's own `requires` or `ensures` (M4.5f1, decision 0065 item 1), or in an expression the compiler folded to a constant (M8, decision 0065 items 2 and 7)" (one text naming both homes); closed arm: "(M8, decision 0065 items 1 and 7)"
- `describe_operation` for `padd`, `psubtract`, `pdiff`: "(M4.5e2, decision 0059 item 1)" to ", inside an expression the front end folded to a constant (M8, decision 0065 items 1 and 2)". NOTE: the design note called these dead; they are LIVE (`pointer_arithmetic_refusal`'s last line, the folded integer constant of question 474, `&ga[3] - ga`).
- `invariant_atom` (L15180): "(a local or an element: M4.5e2; a global: ...)" to "(a local or an element: M8, record 0065 item 1; a global: ...)"
- `spec_block_atom` (was L22565) and `invariant_block_atom` (was L22653): item 18's texts by the place: an `ElemAddr` root with no load step (`&p[i]`, `p + i`): "of an element's address: an element is never the start of an allocation (`&p[i]`, `p + i`; decision 0065 item 18)"; `ElemAddr` with a load step (`pp[i]`): "of an element's value (`owns_block(pp[i])`: M4.8, decisions 0065 items 1 and 18)"; an `AddrOf` root (a local array's decay, `&s.q`): "of the address of a local object (...): no allocation starts there (decision 0065 item 18)" (no session); otherwise the old text with "a local or an element: M4.5e2, decision 0054 item 2" replaced by "a local: M8, decisions 0054 item 2 and 0065 item 1" (invariant: "M8, decisions 0054 item 4 and 0065 item 1").
- dead arms (selected only by a closed gate): 2672, 8825, 8847, 8961, 8963, 16677, 16678, 20201, 13397: `M4.5e2` replaced by `M8` (decision numbers kept or made 0065).

## Questions for the orchestrator (each first says fail closed or unsound)
1. FAIL CLOSED. The home of the wide character types (`wchar_t`, `char8_t`, `char16_t`, `char32_t`, C++ only): the record names M4.6 for "a character type"; I named M8 for them ("this element type"), M4.6 only for `char`, `signed char`, `unsigned char`. Text only; say if they should name M4.6.
2. FAIL CLOSED. `n * m * sizeof(int)` is accepted (count `n * m`, an `int` product with its own `overflow` row); the design note's table row 4 listed it as refused. I followed "the count is any integer expression". Test-mutator has a row for it (D); if you want it refused, say so (one more branch in `counted_size`).
3. NOT A QUESTION, A FACT FOR THE GATE. The volatile-count refusal text cannot be reached (the declaration is refused first, `unsupported_type`); the pinned test must expect that category at the declaration's line. Soundness holds either way (no `volatile` object enters the verifier).
4. FAIL CLOSED. The two item-18 annotation rows in section F of tests-wanted.md (element address, local object address) depend on `place_root`'s result for the encoded `&p[i]`/`p + i`/`&s.q`/array decay (ElemAddr/AddrOf roots) and on those forms reaching `spec_block_atom`'s refusal today; I read this, I did not run it. A first run of the F rows after the patch is built will show whether the text is the item-18 one or the generic one; the category and line do not depend on it.
5. UNSOUND IF MISSED, handled: the count is encoded once and its node is shared by the product and the view's argument; the count has no call, assignment, increment or volatile read; the `comma(product, call)` order puts every row of the product (the count's `conversion`, the product's `overflow`) before the view's `requires 0 <= n`. Everything depends on il-analyst's lowering evaluating a shared node twice without re-encoding (the encoder's own once-per-function rule for effect nodes cannot trigger, the count has none). The test D rows prove the order.

## Not run / pending
Applying the patch, building, regenerating (`build/m4.5e2/s4/final/regen`: the one-object Viper must not change), the rejection diff, and every
new test: not run (task 4, when the orchestrator says). `scripts/format.sh --check` over the patched file: not run in the tree (the scratch copy is clean under the same
clang-format and config). Files: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/s5/edg/`: `encode.cpp`, `h1-encode.patch`,
`tests-wanted.md`, `syntax.sh`, `probe/p1.c` (+ `.il`, `.err`, `v1.c`-`v3.c`); state `build/m4.5e2/s5/edg-backend-2-state.md`.
No process of mine is running; the run lock was taken only for the two short probes.

## Addendum (orchestrator's answers; patch regenerated; still NOT applied to the tree)
- Q1 kept: wide character types stay on the M8 "this element type" text.
- Q2 done: a count that is itself a product is refused. `counted_size` looks through every single-operand cast (written ones too) at the count and, if it is a
  `multiply`, refuses at the call's C line with `unsupported_expression`: "a count that is itself a product (`n * m * sizeof(T)`): a count of more than one factor is M8
  (decision 0065 item 16); assign the count to a local first". This supersedes the report's fact 4 and question 2 above: `n * m * sizeof(int)`, `(n * m) * sizeof(int)`,
  `(size_t)(n * m) * sizeof(int)` are refused; `(n + 1) * sizeof(int)` stays accepted. The check runs after the sizeof-type identity check and before the element-type check.
- tests-wanted.md: the old section D row `heap_array_count_product_of_counts` (accepted) is replaced by a refusal row `heap_array_size_count_product` in section A (three spellings, one file each).
  The volatile pins already expect `unsupported_type` at the declaration's line (section C).
- Syntax check re-run on the formatted scratch copy: exit 0, no output (`-Wall -Wextra -Werror`).
- New scratch `build/m4.5e2/s5/edg/encode.cpp` md5 `d4c585ed88b9634b07dd7393813def88`. New `build/m4.5e2/s5/edg/h1-encode.patch`: 46,446 bytes, 729 lines, md5
  `983dcfc833aa48aee685c5c8277d5ead`; dry application to a copy of HEAD's file (md5 `c1efb9dc85a60b99df08bce67eef87b5`, tree untouched) gives the scratch md5. Not run: the refusal itself (needs the build).
