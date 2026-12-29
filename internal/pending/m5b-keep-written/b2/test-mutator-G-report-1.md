# test-mutator-G, report 1 (M5b keep-written b2), 15:05 New York

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, M = S/test-mutator-G.
Handed back before the runs on asm4: the finding below cannot wait, and this agent has no SendMessage.

## 1. Wrong programs that verify (prover)
- **noreturn, no rule covers it** (M/finding/noreturn_member_type.cpp, and j2.cpp to j4.cpp: a local's type, `sizeof`, a cast):
  `__attribute__((noreturn)) void ex(int); void ey(int);` then
  `std::conjunction<std::is_same<decltype(&ex), decltype(&ey)>, std::allocator<long>>::value_type`.
  Front end and g++-16: `long`; clang++-21: `bool`.  Verified on p3base (the member typedef) / clang contradicts the claim.
  `[[noreturn]]` splits nothing.  **The library's `abort` does the same with no attribute in the user's file**
  (M/finding/noreturn_of_the_library_abort.cpp: verified 8, clang 1), so refusing the attribute in verified files is not enough.
  The split is in `decltype(&f)` of a function that clang holds noreturn; fix direction (a suggestion, not tried): refuse `&f` / `f`
  under `decltype` and `__typeof__` (C7 (vii)) where `f` is declared noreturn in the GNU spelling, or at all where a template argument
  takes the type.  A rule-text change: yours.
- **`__datasizeof`** (M/finding/datasizeof.cpp): `(int)(__datasizeof std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/})`
  verified as 4 on p3base; clang++ gives 8 (g++ has no `__datasizeof`).  The scan of C7 (v) took the word for a declaration word on
  asm4-try2; a later build refused it, but that run is void: check on the final asm4 (the draft row pins it).
- e1/e2 of the C++ library session: p3base verifies both (prover), clang++ exits 1 (-O0) and 232 (-O2), g++ 0.  **The void asm4 refused
  them at the typedef line for C7, but not for noreturn**: without the attribute it refused them the same way (the operand names a
  library member, C7 (i)).  Pinned with a header comment that says so: c7/.../reject_decltype_library_value_over_a_noreturn_function.cpp
  (expected `rej unsupported_expression L15,16`, **to be confirmed on the final asm4**).

## 2. Drafts and premises
New: c7 11 refused files + 1 accepted + its twin + 1 header; commit3 3 refused + 1 accepted + its twin (table in S/COMMITS.md).
`reject_empty_braces_type_wrong.cpp` split (its rows 3, 4, 6 now in `..._type_at_its_place_wrong.cpp`; expect lines of new drafts only).
Premises, measured now: every refused file is verified by p3base's prover; g++-16 and clang++-21 both differ from the claim for every C7
row except those marked harmless in their headers (std::size_t{}, the plain name, decltype(n){}, `return Y{}`, the three
at-its-place rows, decltype_behind_the_name) and `__datasizeof` (clang only).  **C8 rows: only clang++ differs** (g++-16 agrees with the
front end, as in Z's table).  Accepted files: native-ok with both, `main` returns 0 at -O0 and -O2, verified on p3base; twins: their errors.
Headers, merged tree with every set: 15795 of 15795, 0 orphans.

## 3. Not run
On the final asm4: nothing.  `M/asm4-runs.sh [name]` does it (merged tree, hook, prover; fixtures bound over the build's testdata).
Expected lines of the refused rows were last seen on asm4-try* and the replaced asm4: predictions until then.
Also not run: run_tests.py, selftests, format, mutation by code (the list below is by reading asm's sources).

## 4. Mutation (part dropped -> test that fails)
C7 (v): the scan -> behind_punctuation, by_a_macro, command_line, under_sizeof, later_contract, computed_alias;
program headers scanned -> in_a_header; digraphs -> punctuation's last row; unary words `sizeof`, `__alignof__`, `__datasizeof`, `return`
-> behind_a_unary_operator; name lookup -> computed_alias `of_a_plain_name`; builtin with operand -> computed_alias `decltype(n){}`;
declarator rule -> empty_braces_that_hide_no_type `int Amount{}`; `->` -> its `-> Nil {}`; `)`, `]` -> its functions; enum and namespace
heads -> `namespace Quiet {}`, `enum Blank {}`; the check at the constant's place -> type_at_its_place.
**No test can pin** (refused by older rules in any accepted program): class heads, `S() : a{} {}`, `const`/`override`/`final` bodies,
lambda bodies, `return {}` for a scalar, a class template as a temporary.  Unpinned also: the other keywords of the list, a name that
nothing explains, missing facts (exit 3), the system-file skip.  S/asm/src/driver/selftest.cpp had no case for the scan when I looked
(15:00): the unreachable forms have no test at all unless X adds them there.
C8: (a) -> inline_namespace; (b) -> c_linkage; (c) overload set -> function_argument; counting too much (any directive, any C function,
any function argument) -> overload_reach_of_one_function.  **No test can pin:** (a)'s unnamed namespace (no source names one in a
directive), (c)'s function template (a template named as a value is refused by itself).

Counsel: 0 of 1.  Deviations: hook previews on asm4-try*, and runs on the first asm4 before your word (all void, logs removed).
