# Part A's tests, pre-registered (a list; no file is written until record 0075 is filed)

Written 2026-12-15 by the test-mutator, read-only. Record items are the plan's §2 (items 1 and 2) until record 0075 is
filed. Types: `c` = plain `char`, `s` = `signed char`, `u` = `unsigned char`. Every positive carries `verified` and
`native-ok`; its header has `// Pre-registered from record 0075 item N (Part A), before any run`. Every twin names its
positive in `// twin:`, fails for one cause at one line, and is in `tests/memory/negative/`. Default modes `c23, c++20`;
C-only is marked. A twin's `@ L` is the line of the fault in the file as written (`<-- here` convention of the
existing negative tests); category in the table is what is expected, per `tests/README.md`'s categories.

**REVISED 22:5x UTC after the coordinator's decisions: 20 positives (P21, P22 dropped: no `nonstring` attribute), 29 twins (N05, N11, N21, N27, N31, N33, N36 dropped; N35 kept as the no-terminator twin), 5 pins = 54 files.** The first draft was 22 + 36 + 5 = 63 files against the plan's "about 50". Each
positive holds three functions (`_c`, `_s`, `_u`, one per type) so the type triple costs no extra file; each twin seeds
one fault in one of them. Cut order if the orchestrator wants about 55: drop N05, N11, N21, N27, N31, N33, N35, N36
(each is the second twin of a form or a duplicate of another storage's), which leaves 22 + 28 + 5 = 55; the C-only
case P21/P22 stays only if the `nonstring` spelling verifies (fact (a)).

**(Superseded by the REVISED line above where they differ: P21/P22 and the `nonstring` spelling are dropped; fact (a) is settled by report 2.)** **Facts found on the way that change a test (read the notes at the end before approving the list):**
(a) `char s[3] = "abc";` (no terminator, C only) is **not native-ok**: gcc 15.2 and clang 23, with `-Wall -Wextra
-Werror`, both refuse it (`-Wunterminated-string-initialization`), and a positive under `tests/memory` must carry
`native-ok`. The spelling `char s[3] __attribute__((nonstring)) = "abc";` and `[[gnu::nonstring]] char s[3] = "abc";`
both compile silently under both compilers and both pass `cerastes-fe.sh --c23` without a diagnostic; whether `cerastes
verify` ignores the attribute is unknown until the first run (P13/P14 use it; if it is refused the case becomes a pin
and the owner's "longer in C: no terminator" row is a finding). (b) A `size_t` count may not be tested with `0 <= n` or
`n >= 0` (`-Wtype-limits` in `-Wextra` refuses it natively): the positives write `n <= 100`-style bounds only.
(c) A plain `char` index is refused natively too (`-Wchar-subscripts`): the pin is a `rejected` test (exempt).

## Positives (`tests/memory/char_*.c`)

| # | File | Shows | Item | Modes |
|---|---|---|---|---|
| P01 | `char_array_local.c` | a local array of each type with an initializer list; reads and writes of elements; `ensures` on a sum and on a stored value | 1 | both |
| P02 | `char_array_global.c` | a global array of each type: declared with an initializer, read and written by a function, `sizeof` | 1 | both |
| P03 | `char_array_static_local.c` | a `static` local array of each type: written on the first call, read on the second (contract-free pair of functions keeps the value) | 1 | both |
| P04 | `char_array_member.c` | `struct B { char c[3]; signed char s[3]; unsigned char u[3]; }`: a local structure, a member read and written, a structure passed by pointer | 1 | both |
| P05 | `char_value_ranges.c` | each type's range: an `unsigned char` element read is in `[0, 255]`, a `signed char` and a plain `char` element in `[-128, 127]`; a store of 255 into `unsigned char` and of 127 into `char` verify | 1 | both |
| P06 | `char_plain_is_signed.c` | plain `char` reads as signed: `char a[1] = {'\xff'}` gives `a[0] == -1` (and `'\xff' == -1` in C++ where it has type `char`); `unsigned char` of the same bits is 255 | 1 | both |
| P07 | `char_reads_range.c` | `cerastes_reads_range(p, n)` over a parameter of each type: `p[0]` and `p[n - 1]` read, the range given back | 1 | both |
| P08 | `char_owns_range.c` | `cerastes_owns_range(p, n)` of each type: writes `p[0]` and `p[n - 1]`, the range given back, the stored values known after | 1 | both |
| P09 | `char_ptr_arith.c` | `p + i`, `*(p + i)`, `&p[i]` and a walking `q = p + 1` over a character range of each type; the one-past address formed, not read | 1 | both |
| P10 | `char_index_pointer.c` | `p[i]` with an `int` index over a range, read and write (both an owned and a read range) | 1 | both |
| P11 | `char_loop_read.c` | a loop that reads `p[i]` over `reads_range(p, n)` (counts the bytes equal to a value) with its invariants and measure, each type | 1 | both |
| P12 | `char_loop_write.c` | a loop that writes `p[i] = 7` over `owns_range(p, n)` with an invariant that says what is written so far; the ensures says every byte is 7 (`cerastes_forall`) | 1 | both |
| P13 | `char_forall_two_ranges.c` | `cerastes_forall(same_at, a, b, n)` over two character ranges (the `forall_two_arrays.c` shape), each type, and a caller that passes two equal local arrays | 1 | both |
| P14 | `char_forall_fill.c` | a filler that makes every byte `v` and `ensures cerastes_forall(is_v, p, v, n)` on a character range; a caller reads after | 1 | both |
| P15 | `char_seq_pure.c` | a `pure` function from a character range to `cerastes_seq(char)`, `cerastes_seq(signed char)` and `cerastes_seq(unsigned char)` (`seq_range_to_seq.c`'s shape): `len(r) == n`; a `check` on the sequence's length. If the seq of `signed char` or `unsigned char` is refused, that is a finding | 1 | both |
| P16 | `char_size_t_range.c` | `size_t n` as the count of `owns_range`/`reads_range` of each type, `n <= 100` bounds only; a `size_t i` index `p[i]`; an `unsigned` count in a second function | 1 (0060 item 3) | both |
| P17 | `char_size_t_forall_measure.c` | `size_t` count in a `cerastes_forall` and in a loop `CERASTES_DECREASES(n - i)` with `size_t i < n` over a character range; a measure of unsigned type | 1 | both |
| P18 | `char_strinit_local.c` | a local `char s[] = "abc"` (size 4, bytes 97 98 99, `s[3] == 0`), `char s[4] = "abc"` (exact fit) and `char s[6] = "abc"` (shorter: `s[3..5] == 0`), in each type (`signed char`, `unsigned char` too) | 2 | both |
| P19 | `char_strinit_global.c` | the same three forms for a global of each type, read by a function (the global is a value of its initializer) | 2 | both |
| P20 | `char_strinit_static_local.c` | the same for a `static` local, read on a second call | 2 | both |

## Twins (`tests/memory/negative/`; the fault named is the one cause, `@ L` is its line)

| # | File | Twin of | One cause | Expect |
|---|---|---|---|---|
| N01 | `char_array_local_index_high.c` | P01 | `a[3]` on a 3-element `unsigned char` array (read past the end) | `error out-of-bounds @ L<the read>` |
| N02 | `char_array_local_wrong_sum.c` | P01 | the postcondition of the `unsigned char` function (`{200, 55}`, sum 255) claims 256 | `error postcondition @ L<return>` |
| N03 | `char_array_global_index_high.c` | P02 | a global `signed char` array read at its size | `error out-of-bounds @ L<read>` |
| N04 | `char_array_static_local_value.c` | P03 | the second function claims the first call's stored value of a `static` array survives a call that rewrites it | `error postcondition @ L<return>` |
| N06 | `char_value_char_not_unsigned.c` | P05 | a plain `char` element is claimed `>= 0` | `error postcondition @ L<return>` |
| N07 | `char_value_uchar_over.c` | P05 | an `unsigned char` element is claimed `<= 254` | `error postcondition @ L<return>` |
| N08 | `char_plain_is_255.c` | P06 | the twin that assumes `'\xff' == 255` for plain `char` (the plan's wrong-sign twin) | `error check @ L<the check>` |
| N09 | `char_reads_range_write.c` | P07 | a write `p[0] = 1` through a `reads_range` parameter | `error permission @ L<write>` |
| N10 | `char_reads_range_past.c` | P07 | `p[n]` read, one past a read range | `error out-of-bounds @ L<read>` |
| N12 | `char_owns_range_not_returned.c` | P08 | the ensures drops the range (leaves out `owns_range(p, n)` after a callee kept it): the caller then reads | `error permission @ L<read in the caller>` |
| N13 | `char_ptr_arith_past_one.c` | P09 | `*(p + n)` read (one past is formed, not accessible) | `error out-of-bounds @ L<read>` |
| N14 | `char_index_pointer_negative.c` | P10 | `p[i]` with no `0 <= i` in the requires | `error out-of-bounds @ L<read>` |
| N15 | `char_loop_read_no_bound.c` | P11 | the loop invariant drops the `i <= n` conjunct: `p[i]` may be out of the range | `error out-of-bounds @ L<read>` |
| N16 | `char_loop_read_wrong_inv.c` | P11 | the invariant says the count equals `i` (false when a byte matches) | `error invariant-preserved @ L<the invariant clause>` |
| N17 | `char_loop_write_stops_early.c` | P12 | the loop runs to `n - 1`; the `forall` post then fails | `error postcondition @ L<return/closing brace>` |
| N18 | `char_loop_write_past.c` | P12 | the loop runs to `i <= n`; the write `p[n]` | `error out-of-bounds @ L<write>` |
| N19 | `char_forall_two_ranges_differ.c` | P13 | a caller passes two arrays that differ at one index | `error precondition @ L<call>` |
| N20 | `char_forall_two_ranges_short.c` | P13 | the callee's ensures claims the forall for `n + 1` bytes | `error postcondition @ L<return>` |
| N22 | `char_seq_pure_wrong_len.c` | P15 | `len(r) == n + 1` in the ensures of the range-to-sequence function | `error postcondition @ L<return of the pure function>` (or the category 0074 gives its `ensures` of a `pure`: read at first run) |
| N23 | `char_size_t_count_overflow.c` | P16 | `reads_range(p, n + 1)` in a `requires` with `size_t n` that may be `SIZE_MAX` | `error overflow @ L<the count's operator in the contract>` [I: 0060 item 3's obligations in `f__wf`] |
| N24 | `char_size_t_index_past.c` | P16 | `p[n]` with `size_t n` the count | `error out-of-bounds @ L<read>` |
| N25 | `char_size_t_underflow.c` | P16 | `p[i - 1]` with `size_t i` that may be 0 | `error overflow @ L<the `-`>` (unsigned subtraction is checked, 0022) |
| N26 | `char_size_t_measure_negative.c` | P17 | `CERASTES_DECREASES(n - i)` over a loop `i <= n` with `size_t` | `error termination @ L<the decreases clause>` (or `overflow` at the `-` when `i > n`: read at first run; the header names the one that fires) |
| N28 | `char_strinit_local_wrong_byte.c` | P18 | `check s[1] == 'x'` for `s[] = "abc"` (a wrong byte) | `error check @ L<the check>` |
| N29 | `char_strinit_local_past_terminator.c` | P18 | `s[4]` read of `char s[] = "abc"` (size 4): past the terminator and the array | `error out-of-bounds @ L<read>` |
| N30 | `char_strinit_local_short_not_zero.c` | P18 | `char s[6] = "abc"` and a check that `s[4] == 'a'` (a zero is there) | `error check @ L<the check>` |
| N32 | `char_strinit_global_past_terminator.c` | P19 | a read at index 4 | `error out-of-bounds @ L<read>` |
| N34 | `char_strinit_static_past_terminator.c` | P20 | the read at index 4 | `error out-of-bounds @ L<read>` |
| N35 | `char_strinit_nonterminated_read_terminator.c` | P18 (no terminating positive exists: see the notes) | `char s[3]` (no terminator): `s[3]` read, the place a terminator would be | `error out-of-bounds @ L<read>` (c23 only) |

## Pins (`tests/memory/negative/`, `rejected`)

| # | File | Form | Item | Expect |
|---|---|---|---|---|
| X01 | `char_reject_subscript_char_array.c` | a plain `char` index of a `char` array (the existing pins index `int` arrays: `array_reject_char_subscript*.c`) | 1 (`char_subscripts`) | `rejected cerastes-char_subscripts @ L<the index>`, both modes |
| X02 | `char_reject_subscript_char_loop.c` | a plain `char` loop variable as the index of a character range's element | 1 | `rejected cerastes-char_subscripts @ L<the read>` |
| X03 | `char_reject_wide_init.c` | `wchar_t s[] = L"abc";` (C: `wchar_t` is `int`-sized typedef, C++: its own type) | 2 (M8) | `rejected cerastes-unsupported_declaration @ L<decl>` [I: the tag of the site at `encode.cpp` about 3698 for `ck_string`; corrected at first run with the reason in the header, question 160] |
| X04 | `char_reject_utf16_init.c` | `char16_t s[] = u"abc";` (C23 needs `<uchar.h>`: if that header is refused, the C twin is dropped and the C++ one stays) | 2 (M8) | same tag |
| X05 | `char_reject_utf8_init.cpp` | `char8_t s[] = u8"abc";` (C++20 only) | 2 (M8) | same tag, mode c++20 |

## Notes

- **Existing tests Part A flips (F2):** `tests/memory/negative/array_reject_string_array.c` (retired for positives:
  P18's local forms replace it; it is deleted in the working tree, its `expect:` line untouched until then). **The
  plan names "the global and `static` twins of its rule": no such test exists** (by rule, see report 1): P19 and P20
  are new tests, not replacements, and they have no existing must-fail pin to retire (the sites `encode.cpp` about
  16674, 16754 and 16854 have been refused without a pin).
- **Order of writing** (when record 0075 is filed): P18, P01, P09, P16 first (the forms the spike notes name for the
  ports: `char buffer1[7] = "Hello!"` shape, `p + i`, `size_t` counts), run once each; then the rest in table order.
- **Machine share:** 5 verifier runs, the rest through `run_tests.py` with one runner when the orchestrator gives it.
- **What the list does not test** (each is a later part's): a string literal as a pointer value or argument (Part
  C), a `const` array (Part C), `cerastes_string` atoms (Part B), a counted heap block of characters (Part H),
  `main(argc, argv)` (Part M).

- **No-terminator case (settled, report 2):** `char s[3] = "abc";` (C only) has no positive (a `tests/memory` positive needs
  `native-ok` and it warns at `-Wextra`: gcc-15/16, clang-21/23 measured; at no flag and at `-Wall` none warns, so record
  0020 item 5's union rule does not refuse it). It is covered by N35 alone: the three bytes `'a','b','c'` checked, then
  `s[3]` read fails `out-of-bounds`; mode c23 only; its `twin:` names P18 (the exact-fit positive, same storage).
