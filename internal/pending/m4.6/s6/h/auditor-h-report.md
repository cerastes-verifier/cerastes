# Audit H (M4.6 session 6): Part H, heap `char` buffers (record 0075 item 16) -- soundness-auditor report

Window: 2026-12-18 12:58 to 13:30 EST (one round, inside the 60-minute box). Advisor not called.

## Verdict: PASS (soundness). Blocking list: empty.

No wrong program verified. Every attack program either failed with a mapped error at the intended C line or was
refused with a diagnostic. Two should-fix items and one open gate (the Viper lint does not know Part H yet) are below;
none is a wrong program that verifies.

Audited: snapshot `refs/tmp/m4.6-s6-h` = 8c4ddfc7 in
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s6/audit-h-wt (Part H alone:
`git diff refs/tmp/m4.6-s5-c2park -- src`, 8 files, +1125/-55). Binaries:
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s6/frozen/h/ (`sha256sum -c SHA256SUMS`:
all three OK [R]). Rule text: record 0075 item 16 "Amended before H's code" (worktree copy), go-h.md.

Legend: [R] = I ran it and read the tool's output; [I] = read in the code or the emitted Viper only.
Command for every program: `. W/build/env.sh; . W/build/m4.6/s6/frozen/h/env.sh; timeout N $CERASTES_VERIFY verify <file>`
(W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6), run from the scratchpad, at most 2 at a time.
All programs and outputs are in /tmp/claude-1000/s/148884288000/scratchpad/t1 .. t4 (`<file>.out` beside each file).

## Attack 1: the count against the bytes

One-past-the-end store after each spelling; every in-bounds store beside it drew no error (so the failures are not
vacuous). t2/b1.c (C) and t2/b1x.cpp (C++), 14 functions each, 14 of 14 `out-of-bounds` at the marked line [R]:
`malloc(n)`; `malloc(n * sizeof(char))`; `calloc(n, 1)`; `(unsigned char *)calloc(n, sizeof(unsigned char))`;
`(signed char *)calloc(n, sizeof *p)`; `malloc(16)` (p[16]); `calloc(16, 1)` (p[16]);
`(uint8_t *)malloc(16 * sizeof(uint8_t))` (p[16]); `(char *)malloc(sizeof(int))` (p[4]); `malloc(n + 1)` (p[n + 1]);
`malloc(1)` (p[1], one-object path); `malloc(n)` with `0 <= n` (p[0]); `char *p = malloc(n)` without a cast (C) /
`static_cast<char *>(std::malloc(n))`; `calloc(1, 1)` (p[1]).

Literal and folded counts, t2/b7.c, 15 of 15 at the marked line, the store at K-1 accepted [R]: a macro
`N * sizeof(char)`; `sizeof(buf32)` (32); an enumerator (8); `malloc('a')` (97); `malloc(1 + 1)`;
`calloc(2, sizeof(unsigned char))` (reads p[2]); `malloc(2 * sizeof(int))` (8 slots); `malloc((size_t)3)`;
`malloc(sizeof(char) * 2)`; `malloc(9223372036854775807)` (no vacuity: `check(1 == 2)` fails); `malloc(sizeof(char))`
(one object); `malloc(n * 2 + 1)` (2n+1 slots); `malloc(n > 50 ? n : 50)`. t3/v08.c: `calloc(4294967296, 1)`:
p[4294967295] accepted, p[4294967296] `out-of-bounds` [R].

The count's conversion and its own overflow (t2/b2.c, t2/c13.c, t2/b9.c), each an error at the allocation line [R]:
`malloc(n)`, `int` unconstrained: `conversion`; `malloc(n + 1)`: `overflow`; `malloc(u + 1)`, `u == UINT_MAX` (0 in C):
`overflow` ("cerastes does not wrap"); `calloc(n, 1)` `long long`: `conversion`; `malloc((unsigned char)n)`, n == 300
(44 in C): `conversion`; `malloc((size_t)n)`: `conversion`; `malloc(c)` `signed char`: `conversion`;
`malloc(n * sizeof(char))`, n == -1: `conversion`; `malloc(n - 6)`, `unsigned long long` n == 5: `overflow`;
`unsigned __int128` count: `conversion` (bounded, it verifies: t3/r44.c); `(unsigned short)(a + 1)`, a == 65535:
`conversion`; `malloc(a / b)` 3/2: p[1] `out-of-bounds`; `malloc(n > 2)`: p[1] `out-of-bounds`; `malloc(k + k)`
`unsigned char` 200: p[400] `out-of-bounds`.

The count read twice / changed after the call [R]: `malloc(n++)`, `malloc(get())`, `malloc((int){n++})`,
`malloc(n = 5)`, `malloc(strlen(s) + 1)`: refused ("a count with a side effect or a call"); `malloc(({ n++; n; }))`:
refused (enk_statement); `_Generic`: refused; `volatile int` and `_Atomic int`: the type is refused before the count
rule is reached (so `reads_volatile` was not exercised); `malloc((n, m))`: refused (comma_without_effect);
`malloc(k); k = 100;` then p[50]: `out-of-bounds`; `malloc(s->n); s->n = 100;` then p[4]: `out-of-bounds`;
`malloc(*q)` with `*q == 4`: p[4] `out-of-bounds`; `malloc(a[i]); i = 1;`: p[3] `out-of-bounds`.

Other targets and the refused spellings, t3/r*.c, x*.cpp, v*.c, one file each, all exit 2 with the record's text
unless noted [R]: `(int *)malloc(n)`; `bool *` through `malloc(n)`, `calloc(n, 1)`, `malloc(16)`,
`malloc(n * sizeof(bool))`, `(_Bool *)calloc(16, 1)`; `enum E : unsigned char` (C23) through `malloc(n)`,
`calloc(n, sizeof(enum E))`; `wchar_t *`, C `char16_t *`; `(char *)malloc(n * sizeof(int))`;
`(char *)calloc(n, sizeof(int))`, `calloc(n, 2)`, `calloc(1, n)`, `calloc(sizeof(char), n)`, `calloc(n, m)`,
`calloc(n, (m, 1))`, `calloc(n, sizeof(s))`, `calloc(n, -1)`; `malloc(n * 2)`; `malloc((size_t)(n * m))`;
`malloc(n * sizeof(char) * 2)`; `malloc(sizeof(char) * n)`; `malloc(n * sizeof(char[4]))`;
`malloc(n * sizeof(unsigned char))` into `char *` (over-rejection); `malloc(0)`, `calloc(0, 1)`, `malloc(-1)`,
`calloc(-1, 1)`, `calloc(2, 2)`, `calloc(1, 2)`, `calloc(1, 16)`, `calloc(1, sizeof(int))`,
`calloc(2, 9223372036854775807)`; `(int *)calloc(n, sizeof(int))`, `(long *)calloc(n, 1)`, `(int *)malloc(16)`,
`(short *)malloc(16)`; a `bool` count, an enumeration count, a `double` count, `malloc(2.5)` (type refused);
`void *v = malloc(n)`; `realloc` (call_without_contract); `char (*)[4]`; `char **`; `unsigned _BitInt(8) *`;
`vlibc_malloc(n)`, `vlibc_malloc(16)`, `vlibc_calloc(16, 1)`, `vlibc_calloc(n, 1)`. C++: `char8_t *` through
`malloc(n)`, `calloc(n, 1)`, `malloc(16)`, `calloc(16, 1)`, `malloc(n * sizeof(char8_t))`; `char16_t *`, `wchar_t *`;
`enum class E : unsigned char` through `malloc(n)`, `malloc(16)`, `calloc(16, 1)`; `enum E2 : char` through
`calloc(n, 1)`; `bool *` through `calloc(n, 1)`, `malloc(16)`.
Accepted and sound [R]: `calloc(n, true)` and `calloc(n, sizeof(char) + 0)` (n slots, p[n] fails); a typedef chain
`bp_t`/`byte_t` (p[n] fails); C23 `char8_t` (a typedef of `unsigned char` in C: q[n-1] accepted, q[n] fails, t3/c8.c);
`(int *)calloc(4, 1)` verifies as one `int` (the one-object path, unchanged by H: 4 bytes).

[I] `edg_character_type` (encode.cpp:21338) is the one gate of every new route (`chr`): it excludes `bool`,
enumerations, `wchar_t`, `char8_t`, `char16_t`, `char32_t`. The bare-count and literal routes pass the size operand
as written (with the front end's conversion to `size_t`) through `expr()`, and the view's argument is that same VIR
node (or the folded constant), so slots == bytes for a 1-byte element by construction.

## Attack 2: the product's overflow

[R] `malloc(a * b + 0)` (`size_t`, unconstrained): `overflow` at the allocation; `malloc(+(a * b))`, `unsigned`
65536 * 65536 (0 in C): `overflow` (t2/b9.c). Every spelling with an element size other than 1 for a character
target is refused (attack 1's list); `n * sizeof(char)` is `n * 1` with the conversion row on `n`. No spelling found
where the C byte count is smaller than the slot count.

## Attack 3: calloc's zero row

[I] t1/a1.vpr, t2/b1.vpr: the counted calloc view is
`ensures (!(res == null)) ==> (... (len(block_of(res)) == p_n__0) ... && (forall k :: { loc(block_of(res), k) }
((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_schar && (loc(block_of(res), k).v_schar == 0))))`: range
exactly `[0, n)`, wholly under `res != null`; the counted malloc views (`f_malloc__18`, `__23`) carry no `== 0` row
(grep count 0); no `inhale`/`assume` in the emitted programs (grep count 0); lower.cpp:9198 adds the row only in the
counted branch.
[R] t2/b4.c, 15 of 15 marked lines: `check(p != NULL)` fails; `check(p[0] == 1)` fails; a malloc block read:
`uninitialized`; a store then `check(p[0] == 0)` fails; vacuity `check(1 == 2)` after calloc (`unsigned char`) and
after malloc fails; `calloc(16, 1)`: `p[15] == 0` holds, `p[3] != 0` fails; `malloc(16)`: `check(p[3] == 0)` fails
(`check` + `uninitialized`); under `p == NULL` `check(1 == 2)` fails (the row says nothing for null); `0 <= n`:
`p[0]` `out-of-bounds`; use after free: `lifetime`; double free and `free(p + 1)`: `invalid-free`; two calloc blocks
do not share cells. The positive `p[n - 1] == 0 && p[0] == 0` verifies.
[R] `--strict-init` (t2/b4s.c, calloc only): the same 7 failures at the same lines, the positive verifies; a counted
calloc result goes to a plain pointer. A counted `malloc` under `--strict-init` is refused for a plain pointer and
for a `CERASTES_REF_TO_UNINIT` pointer alike; the C2 freeze refuses the `int` form the same way (t3/si1.c), so this
is the existing rule, fail-closed (note N2).
[R] a wider element stays refused (`(int *)calloc(n, sizeof(int))`, `(long *)calloc(n, 1)`).

## Attack 4: the string root (`StrRoot::HeapBlock`)

[I] a1.vpr: the call binds `t := p` and uses `str_fz_schar(block_of(t), offset_of(t), len(block_of(t)))` after
asserting read access to every cell of `[offset_of(t), len(block_of(t)))`: start and end are derived from the bound
value, never from the declaration, so a stale root cannot widen the range.
[R] t2/b5*.c, t2/b9.c, t2/b8.c, t3/v09, v10, y1: a `malloc` block with no store: `out-of-bounds` (no terminator) +
`uninitialized`; calloc then `check(len == 1)`: fails; freed before `strlen`: `permission`; `p` possibly null:
`permission`; `malloc(n)` with only `p[n-1] = 0`: `uninitialized`; calloc, `p[0] = 'a'`, n may be 1: no terminator;
`malloc(4)` filled with four letters: no terminator; `strlen(p + n)`: no terminator; `char *q = p; free(p);
strlen(q)`: `permission`; `p = p + 1` and `p++` with n possibly 1: no terminator; `char *q = p + n`: no terminator;
`calloc(n, 1)` with `0 <= n`: no terminator; `calloc(4,1)` + `memset(p, 'x', 4)`: no terminator; reassigned to
another allocation or to a local array: refused (`cerastes-string`); assigned after the declaration: refused;
an `unsigned char` block through `(const char *)p`: refused (pointer conversion).
Tree tests [R]: heap_char_memset_string.c and heap_char_calloc_string_offset.c verify.

## Attack 5: the mixed unit

[R] t2/b6.c, 7 of 7 marked lines, the positive `m8` verifies: one-object `malloc(sizeof(char))` beside
`malloc(n)`: `one[1]` `out-of-bounds`; double free of the one-object block: `invalid-free`; a `signed char`
one-object block beside a `char` counted block: `one[1]` `out-of-bounds`; a counted block (2 <= n) passed to an
uncounted `owns_block(q)` parameter: `permission` ("may be an array of objects"); in that callee `q[1]`:
`out-of-bounds`; `calloc(1, 1)` beside `calloc(n, 1)`: `one[1]` `out-of-bounds`; `free(many + 1)`: `invalid-free`.
[R] tree tests: heap_char_mixed_owner_store.c `permission` @ L61, own_payload_reject_string.c `permission` @ L28,
heap_char_block_to_one_object.c `permission` @ L25 (each as its `expect:` line says); heap_char_mixed_two_functions.c
verifies. A `CERASTES_OWNING` local receiving `malloc(n)`: `permission` (t3/w01.c); `CERASTES_OWNING_N(n)`: refused.

## Attack 6: nothing else changed

[R] `frozen/h/cerastes-vir-selftest <dir>`: "4626 lowering cases written, 1281 rejection cases checked, 0 problems".
All 4588 lowering `.vpr` of the C2 freeze (W/build/m4.6/s6/c2/st) are byte-identical in the H freeze's output; the
38 new files are `h1a_check_char_element`, `h1a_check_signed_char_element` and 36 `hc*` cases. I did not run Silicon
over the 38.
[R] Viper and map identical between frozen/c2 and frozen/h for heap_array_one_and_n.c, own_payload_char.c,
heap_calloc_int.c, heap_array_walk_pointer.c (4 of the 11848; the full identity proof is the orchestrator's).
[R] the element types the old refusal's neighbours covered stay refused in every new route (attack 1's list).
[R] (grep) the 51 `negative/heap_char_*.c` each carry a category `@ L<line>` (or `rejected <id> @ L<line>`) and a twin; the
28 positives each carry `expect:` lines; I ran 6 of the 79 (3 positives, 3 negatives) and own_payload_reject_string.c.

## Issues

1. **Should fix / open gate (not a soundness hole): the Viper lint refuses every Part H program.**
   `python3 scripts/lint_viper.py t1/a1.vpr t2/b1.vpr` (the worktree's lint at 13:24 EST): 61 problems in 2 files:
   "the element suffix `schar`/`uchar` is not one of the standard integer types of record 0065 item 16"
   (scripts/lint_viper.py:4922), "`method f_calloc__5` is not the trusted typed view of decision 0047",
   "`forall` outside the shapes of decision 0059" on the counted rows, "a marked row over the whole block of a
   pointer". The lint is fail-closed, so nothing unsound passes, but (a) "both lints clean" cannot hold for Commit 8
   until go-h.md's lint item lands, and (b) the zero row is pinned by no lint rule today: the new rule must pin its
   exact shape (range `[0, n)`, inside the `res != null` implication, only in a calloc view whose reason ends
   "every element zero", never in a malloc view), with mutation twins (row widened to `k <= n`, row moved outside the
   guard, row added to a malloc view).
2. **Should fix (latent): the calloc branch reads the operands by position, not through `sh.size_params`.**
   audit-h-wt/src/backend/encode.cpp:31644-31709 uses `ops[1U]` as the count and `ops[2U]` as the element size
   (31674, 31683, 31707), while the malloc branch uses `sh.size_params[0] + 1`. Today only vlibc's
   `calloc(nmemb, size)` and `vlibc_calloc` have a zeroed two-parameter shape (third_party/vlibc/include/vlibc/stdlib.h:48, 78),
   so the positions are right [I]. Failure scenario: a later vlibc routine with a zeroed block whose size parameters
   are not parameters 0 and 1 (an aligned `calloc(align, n, size)`): `f(K, 1, 5)` would be a block of K characters
   over a 5-byte allocation, a wrong program that verifies. Either index through `sh.size_params` or raise an internal
   error unless the routine has exactly two parameters and `size_params == {0, 1}`.
3. **Note: `zero_line` is not tied to an 8-bit element in the checker.** audit-h-wt/src/vir/check.cpp:3695-3718
   accepts a zero-line counted atom for 16/32/64-bit elements; record item 16 (d)'s "the same row for a wider element
   stays M8" is held only by the encoder (encode.cpp:31394-31399, an internal error). Not unsound (a zero-filled
   integer is 0); a checker rule plus one self-test rejection case would close it.
4. **Note (completeness, not soundness): the zero row needs a ground term after a store.** `calloc(n, 1)`, `2 <= n`,
   `p[0] = 'a'; strlen(p)` fails "the buffer passed as a string is not shown to hold a terminator" (t2/b5.c line 26);
   `calloc(4, 1); memset(p, 'x', 3); strlen(p)` the same (t2/b8.c line 32). A `check(p[1] == 0)` first is the
   workaround; worth a line in the documentation or a pinned test.
5. **Note (N2): `--strict-init` leaves no counted `malloc` of characters**: refused into a plain pointer and into a
   marked one (the same for `int` in the C2 freeze). Fail-closed, existing.
6. **Note: record item 16 (a) lists `char8_t` as refused**; that holds in C++ (distinct type, refused in 5 spellings);
   in C23 it is a typedef of `unsigned char` and is accepted like `uint8_t` (sound). The record could say so.
7. **Note: `cerastes-vir-selftest` takes any first argument as its output directory**: `--help` wrote 9252 files
   into `./--help` (my scratchpad; removed; nothing in the repository).

## Not run / not determined

- The other 73 tree tests, the S61 (d) fixtures, the mutation lane, both lints' own test suites, the full
  identity proof, Silicon over the self-test's 38 new lowering cases: the other agents' and the orchestrator's.
- `--strict-owner`; macOS; C++ beyond t2/b1x.cpp and the x*.cpp refusals (t3/w13.cpp failed on my own missing
  include and proves nothing; a class with a conversion operator is refused as a class, so a user conversion as a
  count was not reached).
- `reads_volatile` on a count: unreachable from my programs (the type is refused first).
- The documentation page for the new forms (invariant 8) was not looked at.
- Whether `first_effect`/`literal_write_under` miss an effect-carrying node kind other than the ones tried: each
  kind I tried is refused by the count rule or by `expr()`; an exhaustive walk of EDG's node kinds was not done.
