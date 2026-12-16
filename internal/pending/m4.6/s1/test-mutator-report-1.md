# test-mutator, M4.6 session 1, report 1: the Flips' lists by rule, the names grep, Part A pre-registered

2026-12-15 22:26 to about 22:50 UTC (`date -u`). Worktree `m4.6` at `b646f329`, read-only (nothing under `tests/`, `doc/`,
`scripts/` changed; scratch only under `build/m4.6/s1/test-mutator/`). No verifier run, no `run_tests.py` run.
Marks: [R] read or produced this session, [I] inferred.

## Outcome

- **F1, F4, F5, the names grep: the rules agree with the plan.** F1's 46 files match; F4's list matches; F5 and the
  names grep find nothing to flip.
- **Two places where the plan's list names a file the rule does not find** (not STOPs: nothing is missing a flip, a
  pin is missing): (i) F2's "global and `static` twins of `array_reject_string_array.c`": **there are none**; the rule
  finds the one local file only, so P19/P20 of Part A are new pins-turned-positives with no existing must-fail test to
  retire; (ii) F4's "character cases of the bare `malloc(n)` and `calloc(n, 1)` pins": **none exist** (the bare
  `malloc(n)` pins are for `int *`; no `calloc(n, 1)` pin at all).
- **STOP-class finding, reported as the brief requires (a file the rule finds that the plan does not name):** three
  test files with a `const` local array, `tests/annotations/statements/invariant_range_for.cpp`,
  `tests/annotations/negative/invariant_range_for_var.cpp`, `.../invariant_shadowed_by_range_for_variable.cpp`
  (`const int a[3] = {1, 2, 3};` under a range-`for`), and three with a global `const char *` initialized from a
  literal (`tests/annotations/macros/unrelated_macros.cpp`, `.../negative/macro_in_active_group.cpp`,
  `.../negative/macro_not_in_a_string.cpp`). **None changes verdict [I]:** each is `// expect: golden` or
  `frontend-error` (the annotation front end, `scripts/cerastes-fe.sh`, never `cerastes verify`; `tests/README.md`
  lines 24-30 and 134-150), so the encoder's `const`-array and literal rules do not run on them. Confirm at the first
  `run_tests.py` after Part C (when `const` arrays and literals change); I changed nothing.
- **Commit R: five subjects are not literally in `commit-r-homes.md`'s table** (the homes rule says stop and report):
  see "F1" below, items U1 to U5. A proposed home for each; the orchestrator decides before §3 starts.
- **One test the plan cannot pin as written (Part A):** `char s[3] = "abc";` (no terminator) fails `native-ok` under
  gcc 15.2 and clang 23 (`-Wunterminated-string-initialization`); the plan's "longer in C: no terminator" positive
  needs `__attribute__((nonstring))`, which compiles silently under both compilers and the cerastes front end but is
  unproved under `cerastes verify`. See Part A.

## F1 (Commit R): the rule and the list

Rule [R]: `grep -rln 'M4\.6' tests/` (list: `build/m4.6/s1/test-mutator/f1-files.txt`, the lines:
`f1-lines.txt`) = **46 files, 47 lines** (the plan's 46 files); `grep -rn 'M4\.6' doc/modules/ROOT/examples` = 0 lines;
`doc/` has the one line `memory.adoc:2672` (the orchestrator's). No `expect:` line of any of the 46 contains the text
`M4.6` (the expect grammar names tags and lines, never message text: `rejected cerastes-<tag> @ L<n>`), so rewording a
message changes no expectation. [R]

Classification by `commit-r-homes.md` (K = keep M4.6; the new home otherwise). All are comment lines; each is a
string-only change that keeps the line count.

| File:line | Subject | Class |
|---|---|---|
| `annotations/seq_char.c:4`, `annotations/seq_range_to_seq.c:4` | "M4.6's consumer": a sequence of `char`, a `pure` range-to-sequence function | K (Part A's) |
| the 15 `viper-smoke/memory/s60_*.vpr` (line 125 or 126) | "a `pure` function from a range to a sequence, the M4.6 consumer" | K |
| `memory/negative/array_reject_const_array.c:4` | a `const` array (local) lifted by M4.6 | K (item 11) |
| `memory/negative/array_reject_string_array.c:4` | an array from a string literal "lifted by M4.6" | K (item 2) |
| `memory/negative/global_array_reject_qualifiers.c:7` | `const int table[3]` global "the const rule is tested before the array rule: M4.6" | K (a global `const` array, item 11) |
| `memory/negative/reject_string_literal_pointer.c:4` | `const char *s = "abc"` "re-expected by M4.6" | K (item 10) |
| `memory/negative/heap_array_signed_char.c:4`, `heap_array_unsigned_char.c:4`, `reject_malloc_count_char.c:4` | `signed char`, `unsigned char`, `char` counted blocks | K (item 16) |
| `memory/negative/heap_array_char16.cpp:4`, `heap_array_wchar.cpp:4` | "a character element type, M4.6 (or M8)" for `char16_t` and `wchar_t` | **M8** (wide and UTF element types) |
| `memory/own_payload_char.c:4` (two occurrences), `memory/negative/own_payload_char_leaks.c:4` | "a counted `char` block is a string payload, M4.6" | **M8** ("(a string: M8)") |
| `memory/negative/own_payload_reject_string.c:4` (first: "home M4.6") | a string payload of an owning node | **M8** |
| `memory/negative/array_literal_reject_const.c:4` | a `const`-qualified array compound literal | **S15** |
| `memory/negative/array_rows_reject_const.c:6` | a `const` row parameter, ruling 352 | **S15** |
| `memory/negative/reject_address_of_const_global.c:4` | the address of a `const` global | **S15** |
| `memory/negative/reject_case_const_address_taken.cpp:4` | a `const` local whose address is taken ("const objects as cells") | **S15** |
| `memory/negative/reject_free_const.c:4` | `free` of a pointer to `const` | **S15** |
| `memory/negative/reject_marker_const_pointee.c:4` | a marker (`ref_to_uninit`) on a pointer to a `const` object | **S15** |
| `memory/negative/reject_struct_const_member.c:4`, `reject_struct_const_object.c:4`, `reject_struct_const_pointee_contract.c:4`, `reject_struct_global_const.c:4`, `reject_struct_literal_const_address.c:4`, `reject_struct_static_const_local.c:4`, `reject_struct_value_const_param.c:4` | `const` structure objects, members, a compound literal's address, a `static const` structure, a by-value parameter | **S15** |
| `memory/negative/static_local_const.c:4` | `static const int k = 9;` (a scalar; the comment says "naming M4.6") | **S15** (scalar) |
| `memory/negative/struct_array_reject_members.c:11` | "a const array (M4.6)" as a **member** (line 26 `const int a[4];`) | **S15** (a `const` array member) |

**Not literally in the table (U1 to U5), with the home I would give; the orchestrator decides:**
- **U1 `annotations/pp_raw_string_harmless.cpp:4`**: "a raw string object in code is not supported by the verifier:
  M4.6". A C++ raw string literal in code is a narrow string literal in another spelling. Not named in §1 or P93
  (a) (which lists `u8`, `L`, `u` forms). If P93 (a) shows the IL gives a raw literal the same node as an ordinary
  one, it is built (K); otherwise M8. **Proposal: K until P93 (a) reports, then follow it.**
- **U2 `memory/negative/pred_reject_body_range.c:4`**: "(home M8: ranges in a body; M4.6's planning may take one for
  strings)". The planning did not take one: §1's M8 group has "an atom in a ... predicate". **Proposal: "(home M8:
  ranges in a body, strings included)".**
- **U3 `memory/negative/own_payload_reject_string.c:4` (the second and third occurrences, "the M4.6 character rule,
  which fires only for a variable count" and "instead of the M4.6 rule") and line 5 "(M4.6)"**: these name the
  *mechanism* (the counted-character-block allocation rule, which Part H lifts), not a home. The test keeps its
  `expect:` line after Part H (F4), refused then by the payload rule. **Proposal: keep these three as M4.6 now; Part
  H's test-mutator rewrites them (still no `expect:` change).**
- **U4 `memory/negative/own_payload_char.c:4`** is a *must-verify* positive whose comment carries the same phrase
  twice; same class as `own_payload_char_leaks.c` (M8, "a string: M8"). Listed only because it is a positive (no
  verdict change).
- **U5 `memory/negative/reject_free_const.c:4`'s phrase "the typed view has no const object (M4.6)"**: the table
  has "`free` of a pointer to `const`: S15"; I read it as that. No action unless the orchestrator reads it otherwise.

The F1 rule found no test file that the plan's 46 omits.

## F2 (Part A): arrays initialized from a string literal

Rule [R]: every `<char type> <name>[...] = [{] <literal>` in `tests/` and `doc/modules/ROOT/examples`
(`grep -rnE '(char|wchar_t|char8_t|char16_t|char32_t)[^;=(]*\[[^]]*\][^;=]*= *\{? *(u8|u|U|L)?R?"'`, and the wider
`'\] *= *\{? *(u8|u|U|L)?R?"'`) finds **one line**: `tests/memory/negative/array_reject_string_array.c:10`
(`[[maybe_unused]] char s[] = "abc";`, `expect: rejected cerastes-unsupported_declaration @ L10`, modes c23 and c++20).
**There is no global or `static` twin** (the sites `encode.cpp` about 16674, 16754, 16854 have no pin). No wide or UTF
literal initializer exists in any test. The list of every literal in code, 278 lines in 136 files (static assert
messages, `_Pragma`, `assert` expansions, the raw strings above, `const char *` globals), is
`build/m4.6/s1/test-mutator/literals-in-code.txt`; **only `reject_string_literal_pointer.c:7` and
`reject_string_constant.c:10` (`(long)"abc"`) put a literal into code a verifier reads** [R, by reading the list];
`reject_sizeof_string.c:9` and `reject_decltype_array.cpp:9` put one in `sizeof`/`decltype`.

## F3 (Part C): `const` arrays and literal pointer

Rule [R]: `grep -rnE '(^|[^a-z_])const +[a-z_ ]*[a-z_0-9]+ *\[[^]]*\]'` over `tests/` and the examples, comments removed
(list `f3-const-array-files.txt`, 17 files):
- **flip in Part C:** `array_reject_const_array.c` (local, `const int a[3] = {1,2,3}`, L10), `global_array_reject_qualifiers.c`
  (its `const int table[3]` line L11 only; L12 `volatile` and L13 `_Atomic` keep), `reject_string_literal_pointer.c`
  (L7). **A "`static const` array pin" does not exist**: the only `static const` in code is
  `static_local_const.c` (a scalar: S15, keeps its `expect:`) and the structure pin (S15).
- **keep:** `reject_string_constant.c`, `reject_sizeof_string.c`, `array_rows_reject_const.c` (`const int a[][3]`,
  `const int (*a)[3]`, `const row *a`: three `expect` lines, ruling 352), `array_literal_reject_const.c` (a `const`
  compound literal: S15), `struct_array_reject_members.c` L26 (a `const` array member: S15), and the `const T a[]`
  *parameters* (`array_param_*reads_bound*`, `*reads_empty*`, `forall_reject_f_static.c`: pointers, not arrays).
- the three annotation tests above (U-class finding).

## F4 (Part H): heap character blocks

Rule [R]: `(malloc|calloc|...)` with a character type in the cast or target, comments removed: `heap_array_signed_char.c`
(L13), `heap_array_unsigned_char.c` (L13), `reject_malloc_count_char.c` (L13), `own_payload_reject_string.c` (L23: keeps
its `expect:`), and the non-flip files `own_payload_char.c` L22 and `own_payload_char_leaks.c` L22
(`(char *)malloc(sizeof(char))`, one character: verified today, unchanged), `heap_array_char16.cpp` and
`heap_array_wchar.cpp` (stay refused: M8). The bare `malloc(n)` pins are `(int *)malloc(n)`:
`heap_array_size_bare_int.c`, `reject_malloc_size_variable.c`, `reject_malloc_size_wrong_constant.c`,
`reject_malloc_size_zero.c`, `reject_malloc_count_const_four.c`, `heap_array_size_call.c`: **all `int *` targets, all
keep** (item 16: `malloc(n)` for another target is M8). **No `char`-target bare `malloc(n)` or `calloc(n, 1)` pin
exists** (no `calloc(n, 1)` anywhere): Part H writes them new. Self-test case: `h1a_check_char_element`, one,
`src/viper/selftest_cases46.inc:126` (the comment at :125 names M4.6 for "a character", keep) [R].

## F5 (Part M): `main` with parameters

Rule [R]: `grep -rnE '\bmain *\('` over `tests/` and the examples, comments removed, minus `main(void)`/`main()`:
**no output** (917 files mention `main(`: all parameterless); `grep -rnE 'argc|argv|\benvp\b'` finds nothing in any
test or example (only unrelated `.golden` text is not searched: the grep covered goldens and found none). Both modes
(a `.c` and a `.cpp` file are covered by the same grep). Agrees with the plan: none pinned.

## The names grep

Rule [R]: `grep -rnwE '(vlibc_)?(strlen|memcpy|memcmp|strcmp|strcpy|memset)'` and the wider substring
`str(len|cmp|cpy)|mem(cpy|cmp|set)` over `tests/` (goldens included) and `doc/modules/ROOT/examples`, and
`__vlibc_`: **no test defines or declares one of the twelve names or any `__vlibc_` name.** Mentions:
- `tests/edg-smoke/libcxx_headers.c:11,15,16`: `#include <string.h>`, calls `strcpy(buf, "hi")` and `strlen(buf)`;
  `expect: frontend-ok`, stock cpfe (never `cerastes verify`): **no change of verdict [I]**.
- `tests/edg-smoke/libcxx_headers_cerastes_fe.cpp:75`: the word `memcmp` in a comment (the file includes `<string>`;
  `frontend-warning`, the cerastes front end, not the encoder).
- `#include <string.h>`, `<cstring>`: only `libcxx_headers.c`. `#include <string>`: `libcxx_headers.cpp` and
  `libcxx_headers_cerastes_fe.cpp`. No test of `tests/memory`, `tests/scalar`, `tests/vlibc` or the examples includes
  a string header, directly (transitive inclusion through `<stdlib.h>`/`<cstdlib>`/`<assert.h>`/`<stdio.h>`: glibc's
  do not include `<string.h>` [I]).
- **No test calls one of the six** in code `cerastes verify` reads (`call_without_contract` today): the list is empty
  apart from `libcxx_headers.c` above. `tests/vlibc/trusted_contracts.txt` has no `str*` or `mem*` row.
- When vlibc's header gives them contracts, the only tests that see the header are `tests/edg-smoke/libcxx_headers*`
  (front-end only): confirm they are unchanged at Commit 3 (Part V), when the shim directory first holds `string.h`.

## Part A, pre-registered

`build/m4.6/s1/test-mutator/part-a-tests.md` (full table; 22 positives `tests/memory/char_*.c`, 36 twins and 5 pins
in `tests/memory/negative/`: 63 files, cut to about 55 by dropping 8 named rows). Highlights:
- every form of item 1 for the three types, one file per form with three typed functions; `size_t` counts in a range,
  a quantifier and a measure with twins for a count that overflows, an index past the count, an unsigned underflow
  and a negative measure; item 2 in local, global and `static` local storage (exact fit, shorter, longer), twins for a
  wrong byte and a read past the terminator, the plain-`char` signed twin (`'\xff' == 255`);
- five pins: a plain `char` index of a `char` array (two forms) and the wide and UTF initializers (`wchar_t`,
  `char16_t`, `char8_t`: home M8).
- **Facts that need a decision before the files are written:**
  1. **`char s[3] = "abc";` is not native-ok** (gcc 15.2 and clang 23, `-Wall -Wextra -Werror`, both
     `-Wunterminated-string-initialization`) [R: ran both on the scratch files]; a positive under `tests/memory` must
     carry `native-ok`. `char s[3] __attribute__((nonstring)) = "abc";` and `[[gnu::nonstring]] char s[3] = "abc";`
     compile silently under both and under `scripts/cerastes-fe.sh --c23` [R]. Proposal: P21 and P22 use the
     attribute; if `cerastes verify` refuses it, the no-terminator case becomes a pin (home: the orchestrator's
     call) and record 0075 item 2's "longer in C" is untested by a positive. The braced spelling `{'a','b','c'}` is
     already accepted and is not the same IL.
  2. `size_t`/`unsigned` counts: `-Wtype-limits` (in `-Wextra`) refuses `0 <= n` for unsigned `n` natively; the
     positives write upper bounds only. The twin for "a count that overflows" is an `n + 1` count in the contract.
  3. `char s[2] = "abc"` is a front-end error (excess initializer), not a cerastes test; not listed.
  4. A signed or unsigned char array initialized from `"abc"` is valid in C and C++ (`[dcl.init.string]`); both
     compilers accept the `signed char`/`unsigned char` forms natively in both modes [R: `nt2.c`, `nt2.cpp`].
- Expected categories marked [I] (an `overflow` for `n + 1` in a contract, a `termination` for the measure) are corrected
  after the first run only with the reason in the header (question 160) and listed in the report that follows.

## Files and processes

Written: `build/m4.6/s1/test-mutator/{part-a-tests.md,f1-files.txt,f1-lines.txt,f3-const-array-files.txt,literals-in-code.txt,ctx.py,lits.py,nt*.c*,ns*.c}`,
`build/m4.6/s1/test-mutator-state.md`, this report. Changed under `tests/`, `doc/`, `scripts/`: nothing. Processes
started: none (a few `gcc`/`clang`/`cerastes-fe.sh` front-end runs, all finished). Stopped here: §3 (Commit R's test lines) waits for the
orchestrator's word that the baseline is in; the answers needed first are U1 to U5 and the `nonstring` decision.
