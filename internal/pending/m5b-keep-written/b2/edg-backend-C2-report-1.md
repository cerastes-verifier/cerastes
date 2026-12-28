# edg-backend-C2, report 1: the last fixes of the encoder and of the text scan

S = build/m5b-keep-written/b2. Build **S/frozen/asm2** = 89aeba1843 + the four diffs over fork **b624218d9f** (checkout `S/fork-b624`, a detached worktree of the clone,
4.7 GB; generated headers `S/edg-backend-C2/gen-b624`, byte-equal to edg-backend-F's but for the source path). `S/asm/build` is configured to these two now.

## Diffs (S/drafts/final/, apply in this order on main's code; each stage compiles)
| File | Holds | Files |
|---|---|---|
| `macos.diff` | `pass_range_end`: `std::to_string(static_cast<unsigned long long>(..))`; no other such value in half B's lines | encode.cpp |
| `c7.diff` | C7 as before, plus S2, T2-1, T2-2, T2-3, T2-5 and the note on `behind_library_name` | encode.cpp, annotation_checks.{h,cpp} |
| `literals.diff` | 2029, 2034, 2038 (A), the words of rule (4''') | pp_scan.{h,cpp}, selftest.cpp, two_readings.cpp |
| `commit3.diff` | c4, back, c5, B1, 2038 (B) | encode.cpp, pp_events.cpp |

## What each new rule does
- **S2.** `of_cxx_library`: an object or member is the C++ library's if it is in `std` or in a system directory that holds `vector` (none found: every system file, as before).
  `stdin`, `tm::tm_year`, `sockaddr_in::sin_addr` are accepted under `sizeof`, in a bound too; `std::string::npos`, `std::pair<..>::first` stay refused.
- **T2-1, T2-3.** `check_all_spec_references` reports `cerastes_old_`, `cerastes_old_value_`, `cerastes_whole_`, `cerastes_unfolding_` in a type in code (`spec_call_in_code`).
  Why `_old_value_` was left out: record 0074 item 2 left it as an older gap for M8 ("unevaluated only"); the reason protects nothing but contracts and `pure` bodies, which stay exempt.
- **T2-2, comma.** New `stands_in_specification(e, in_copy)`: the `cerastes_old` pass needs the cast outside every type and `e->type` the unnamed pointer; the comma of
  `cerastes_unfolding` is accepted only in a specification (the macros' own `typeof` copies included).
- **T2-5.** A call in C is on C7's list only where `one_declaration`: one function or template of the name in the program, not `overloadable`. C4 uses the same function.
- **B1.** A call in a bound needs `one_declaration` (operators never have one) and no node whose type, variable type or routine type names a type of the C++ library.
- **2038 (A).** In C++ text, `-D` and macro texts: an integer literal above 2^63-1 without `u` that is decimal or has `z`; `ambiguous_source_text`, skipped groups too.
  In a system macro the argument of `UINT64_C`, `__UINT64_C`, `UINTMAX_C`, `__UINTMAX_C` is passed (the headers' limits write them so).
  Comparison (`edg-backend-C2/lit/`, all bases and suffixes at the int, long and u64 borders): the only differences among texts all accept are these; z is the finding sent to you.
- **2038 (B).** In the last gate, at a call by name in verified code (a `decltype` included): where the name has more than one declaration or is an operator, an argument at a
  position where some function of the name takes a pointer, `nullptr_t`, member pointer or class may not be an integer zero other than one literal token, a name or a call.
  `unsupported_expression`: "an overload picked by a zero that not every compiler takes for a null pointer (write `0` or `nullptr`; record 0084)". Default arguments are passed over.
  Comparison (`edg-backend-C2/npc/`, about 180 spellings): the front end differs from both compilers in several ways (it takes `false ? 1 : 0` and `true ? 0 : 1` for a null
  pointer). Every spelling on which the three differ is refused or already was; `false`, `'\0'`, named constants and `__null` stay accepted.

## Over-refusals that are new (all fail closed)
- (A) `UINT64_C(14695981039346656037)` written in the program (hexadecimal works; a `u` inside does not compile).
- (B) computed zeros of `int` that every compiler agrees are no null pointer (`1-1`, `int(0)`, `(long)k0`), at such a position; a name that any function template has makes every
  position count.
- (B1) operators in a bound.

## Proof on asm2
- `cerastes --selftest` 1,703 passed; `cerastes-vir-selftest` 5,947 cases, 0 problems; no `worktrees/cxx-library` path in the binary.
- Hook over the 1,230 verified tests that name the operators (with them the 449 that name `cerastes_old`, `cerastes_whole` or `cerastes_unfolding`): 2,341 runs, all reach Silicon.
  One was refused on the first build (`constant_front_end_made_values.cpp` L102, a default argument `{}`): fixed.
- Audit B's, T's and T2's programs and my probes: refused but the intended controls, and `k4.c` (the fork, question 2039: b624218d9f does not have it).
- Prover: h1.c, `tm_year`, `stdin` in a bound and `constant_front_end_made_values.cpp` verify.
- clang-format clean.

## Draft tests that do not match (for test-mutator-E; run with the hook before the last two changes, `edg-backend-C2/drafts.log`, 88 of 115 lines ok)
- `2029/.../reject_large_decimal_literal.cpp`: the category is `ambiguous_source_text`, lines right.
- `c7/.../reject_old_in_a_type_in_code.c`: one more `frontend-warning set_but_not_used @ L30`.
- `c7/.../reject_operand_type_overloaded_call.c`: `sqrt(float)` at L11 is refused as a type first and hides L10; split it.
- `c7/.../sizeof_operand_old_const{,_wrong}.c`: `cerastes_reads(p->a[2])` is an M8 form (L20, L21); the same on asm1.
- `commit3/.../reject_array_bound_call_overloaded_wrong.cpp`: two more `unsupported_type` lines.
- `commit3/.../reject_array_bound_call_library_alias_wrong.cpp`: **accepted**, see decision 1.
- `2029/scalar/literal_raw_over_lines{,_wrong}.cpp`, `back/.../literal_lengths_raw{,_wrong}.cpp`: `back` refuses a raw literal over a line's end as a macro's argument as a length
  (Audit B, S2); the same on asm1.
- `2029/annotations/...` and `c5/...`: `cannot_open_file` under my runner only (they need the tree; not judged).

## For you to decide
1. `std::ios_base::openmode{}` leaves no alias in the IL (a plain `unsigned` constant), so C4's "an alias either" holds only for what the front end keeps (casts, variables,
   parameters, return types). With one declaration it cannot pick anything. I suggest the record says so and the draft uses `(std::ios_base::openmode)0`.
2. The raw literal above: lift it in `back`, or pin the refusal and name it on the page.

## Page text to add (`S/drafts/pages.py` is not mine)
- c7: a call in C needs the only function of its name (`<tgmath.h>`); `cerastes_old` and its kin in a type in code are refused; members and objects of C headers are fine in C++.
- 2029: "a number above 9223372036854775807 without a `u`, decimal or with `z`" (pages.py already has this sentence).
- commit3: the zero's message is the one above.

## Not run
`run_tests.py`, the whole regeneration, the scripts' self-tests, lint, docs, macOS, a comparison of refusal texts. `drafts/{c5,back}/selftest.diff` are not part of my diffs.
Counsel calls: none. Left in place: `S/fork-b624` (remove with `git -C <clone> worktree remove`; asm2 was built from it), `S/edg-backend-C2/` (388 MB). I started no run that is still going;
a `cerastes-vir-selftest` under `S/proof/asm2/` is not mine.
