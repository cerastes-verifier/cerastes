# edg-backend-h2 report 1 (M4.6 session 6, Part H's encoder code), 2026-12-18 ~18:10Z

## Outcome
Part H's encoder side is written and built together with il-analyst-h2's VIR half (the patch was already applied when I
built): `cerastes`, `cerastes-fe`, `cerastes-vir-selftest` build with 0 warnings; `scripts/format.sh --check` clean (135 files).
Every go-h spelling was probed once through the regeneration hook, the positives and twins also under real Silicon (one run
at a time, share 2). **Existing programs: nothing changes**: a full regeneration of tests/ and doc (12,074 files, -j 2,
558 s, `regen_vpr.py`) compared with `$S/c2/vpr` by `vprdiff.py`: 11,844 entries in both, **11,844 byte-identical**; the 4
"only in base" entries are C2's own move of `forall_not_memcmp_like_inverted.c` and `forall_not_or_chain_wrong.c` to
tests/long (not mine); 230 entries only in the new tree (new tests of other agents). Not run by me: the VIR self-test's
case files (il-analyst-h2's), `run_tests.py`, any lint. I did not freeze or commit.

## Files changed [R: git diff]
- `src/backend/encode.cpp` (Part H only; C2's lines untouched; `format.sh` reformatted only my lines, checked by diff).
- `internal/encoding.md`: the paragraph "Heap `char` buffers (M4.6 Part H ...)" after "Heap arrays of integers", and the
  question-649 paragraph before "Item 1's exception (F1)".
- No change to `src/driver` or `include/cerastes.h`.

## What the code does [R: encode.cpp]
- `CountedSpelling` {count, extra, literal}; `small_constant_value`; `counted_size(..., CountedSpelling* sp)` in the
  order of record 0075 item 16 (b): (1) `calloc` with two size parameters: non-character target = today's loop (text
  amended: "a type other than a character type ... `calloc(n, 1)` of a character type is built"); character target:
  second operand not a constant -> T3; both constants -> `calloc(1,1)` one object, `calloc(K,1)` with `K>=2` and the
  Platform allocator a literal count, anything else (`calloc(0,1)`, `(4,4)`, `(1,16)`) `NotCounted` = today's refusal
  and text; count non-constant: element size != 1 -> T2, vlibc -> refuse, `count_is_repeatable`, `Counted` (count `ops[1]`,
  extra `ops[2]`); (2) one size parameter: constant -> literal count for a character target of the Platform allocator with
  `K>=2`, else `NotCounted`; vlibc refuse; (3) the multiply path unchanged, the old "a counted allocation of a character
  type ... M4.6" refusal deleted (a character type now reaches `Counted`; `char8_t` etc. stay in the old `else`); the
  effect/volatile tail is the lambda `count_is_repeatable` (same texts); (4) the bare count: character target only; EDG
  type integer, not `bool`, not an enumeration; not a product looking through every cast (`malloc((size_t)(w*h))`); no
  effect/call/`volatile`; `malloc(n)` for another target keeps its text plus "; `malloc(n)` counts bytes, a counted
  allocation only for a character target (record 0075 item 16)".
- `counted_count_allocation` (next to `counted_allocation`): `expr(count)` as converted, `core` = prod without `ReportAt`,
  a literal count's argument is `b_.int_const(prod->type, K)`, `comma(prod, call(view, {core}))`, `calloc`'s element-size
  operand encoded for its own rows and put first when it is more than a constant.
- `heap_view`: guard (Platform `malloc` of an integer pointee, or Platform `calloc` with two size parameters and a
  character pointee, an integer count); the atom is `counted_block_atom(res, n, l, sh.zeroed)`; the struct zero block is
  skipped for a counted view; `result_init` stays `RefToUninit` only for `malloc` (`sh.result_uninit`), `None` for `calloc`;
  reason text uses `pointee.view_name()`.
- String root: `string_shape(a, pointee, bool declaration)`; with `declaration` (only `initializer()` passes true) it
  peels `Comma`/`ReportAt` from the initializer and accepts a `Call` of a counted heap view (`counted_heap_view(fn)` over
  `heap_views_`) whose result pointee is the callee's character type: `StrRoot::HeapBlock`, `root` = the call. An argument
  of a call is never such a root.
- `heap_call`'s hint line gains the character spellings.

## Probes [R: `$S/edg-backend-h2/probes/*.c`, results `out/`, `out2/`, `out3/`, `out4/`]
Hook (no Silicon), c23 unless noted: accepted (exit 3): `malloc(n)`, `malloc(n * sizeof(char))`, signed/unsigned,
`calloc(n,1)`, `calloc(n, sizeof(T))`, `calloc(n, sizeof *p)`, `malloc(m + 1)`, `malloc(c ? a : b)`, `malloc(16)`,
`malloc(16 * sizeof(char))`, `calloc(16,1)`, `calloc(16, sizeof(char))`, `malloc(1)`, `calloc(1,1)`, `uint8_t`,
unbounded `size_t m`, C++20 `static_cast<char *>(std::calloc(n, 1))` / `std::malloc` / `calloc(n, sizeof(*r))`, and under
`--strict-init` the `calloc` string probe is accepted (no uninit marker), the `malloc` one refused as an `int` block is.
Refused (`unsupported_expression` at the allocation line): `malloc(n)` into `int *`/`short *`/`wchar_t *`, `malloc(0)`,
`calloc(0,1)`, `calloc(4,4)`, `calloc(n,2)` (T2), `calloc(n,n)`, `calloc(1,n)`, `calloc(sizeof(char),m)` (T3),
`calloc(m, sizeof(int))` into `int *`, `malloc(m*m)` (no-sizeof text + hint), `malloc((size_t)(w*h))` (product count),
`malloc(sizeof(char)*n)`, `malloc(n++)`, `malloc(strlen(s)+1)`, `malloc(b)` with `_Bool b` (new text),
`vlibc_malloc(n)`. String: `strlen(p)` of `char *p = calloc(n,1)` verifies (Silicon), `strlen(malloc'd p)` after `p[0..2]`
stores verifies, `strlen((char*)calloc(n,1))` is `string` refused ("a call's result"), `char *p = NULL; p = calloc(..); strlen(p)`
is `string` refused ("no declared root", D-H5).
Silicon (setsid timeout 200, one at a time, none left running): verified: `p_calloc_lit`, `p_mixed` (a one-object `char` and
a counted block, one function), `p_str_calloc`, `p_str_malloc_built`, `p_uchar` (calloc), `p_unbounded`, `v_lit_ok`, `w_calloc_zero`
(`p[7] == 0`), `w_fill` (a loop). Twins fail as expected: `v_leak` leak, `v_past` `p[n]` out-of-bounds, `v_lit_past` `p[16]`
out-of-bounds, `v_neg` conversion, `w_calloc_nonzero` check, `w_strlen_wrong` check, `w_strlen_malloc_nothing`
out-of-bounds ("not shown to hold a terminator") plus uninitialized.

## For the orchestrator and the lint-owner
1. **Exact counted-view reason tails** (the lint pins them): `...; typed view: an array of <T> (1 bytes each), a count n of
   them, decisions 0047 and 0065 item 16, record 0075 item 16` for a character `malloc`, and the same `, every element zero`
   for `calloc` (full: `vlibc: calloc returns NULL or the start of a new allocation of nmemb * size bytes, all zero (C23
   7.24.3.2); typed view: an array of signed char (1 bytes each), a count n of them, decisions 0047 and 0065 item 16,
   record 0075 item 16, every element zero`). `<T>` is `signed char` or `unsigned char` (`view_name()`); non-character
   views keep today's text byte for byte (proved by the 11,844 identical files).
2. **Rejection texts that changed** (for the raw-text proof): the non-character `calloc(n, ...)` text (names the built
   character form); the bare-variable/call and sum texts for a non-character `malloc(n)` (clause appended); the
   "a product with another factor, no sizeof" text gains a hint for a character target only; `heap_call`'s hint line for
   a non-converted allocation; deleted: "a counted allocation of a character type ... M4.6". New texts: T2, T3, the
   non-integer-count text, the bare product-count text.
3. **A decision made inside D-H2** (say if you want it otherwise): a literal count is any integer constant `K >= 2` of a
   character target, including a folded `sizeof` (`(char *)malloc(sizeof(int))` is now a block of 4 chars; it was refused as
   "4 bytes ... (1 bytes)"). The byte count is exact, so I take it as sound, but it is wider than the record's two spellings
   `malloc(K)` / `malloc(K * sizeof(T))` (the front end gives them all one constant node, so it cannot be told apart; refusing
   a `sizeof` original would need a second test).
4. Texts and the one-object path of `own_payload_char.c` are unchanged (`p_mixed` verifies; own_payload_* Viper identical).
5. Nothing found wrong in C2's code.
6. Open in the VIR half (not mine): the self-test and il-analyst-h2's state; I did not run `cerastes-vir-selftest <dir>`.

## Processes
None left: regen finished, no `cerastes`/java of mine running (checked `ps`).
