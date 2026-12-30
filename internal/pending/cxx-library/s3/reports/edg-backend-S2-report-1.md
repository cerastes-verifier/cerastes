# edg-backend S2, report 1: the repair after Audit S is built and proved; nothing blocks
**Files.** S/s-final.diff (part S whole, on top of x-final sha 85924c3a, frozen/x4 era), S/s-fix.diff (the repair alone, on HEAD+x-final+s), S/frozen/s2, tree S/s2-wt (= HEAD + x-final + s-final). Only src/backend/encode.cpp. If x-final changes: reset, apply x-final, s.diff, then S/edg-backend-S2/edit{,2,3,4}.py, format.
## Built
- (f): LayoutPod no/yes/unsure as the addition says; a base or [[no_unique_address]] class that is unsure is still accepted if EMPTY or with NO TAIL PADDING under any reading (both approved by main: empty_class, data_end). Message: "... that GCC and Clang may lay out differently (`D` stands in it ...)". One rule for both libraries.
- decltype/typeof: refused on the typeref chain only where the program wrote the expression (option 2; unknown position refused).
- alignof over a reference type: the IL drops the reference and the decltype with it, so `alignof(X)` is refused when the program's text has any decltype/typeof-of-expression giving X& or X&& (over-refusal only in such a program).
## Measured
- Price: of 9,742 (libstdc++) and 8,538 (libc++) sizeof/alignof rows, (f) and the decltype clause refuse NONE more than before the repair (refused sets identical, 1,409 / 1,521, all by older rules). std::string, containers, tuple, optional, iterators, views all stay.
- Audit n2 (1,715 nested rows): all 35 differing types refused; 77 equal-size types refused too, every one holding a `*_result`.
- Attack, program classes: 1,680 member/special-member/base shapes (g++-16, g++-15, clang): 0 accepted shapes differ (behind NUA member, base, in_found_result<D>).
- Evidence for empty/no-tail (empt.py): 226 empty-class shapes x 12 positions (base, member, twice with one type, beside a member of the type, three deep, alignas): 1,880 accepted (D, position), 0 differ in size, alignment or offsets; 832 refused, 88 of which differ.
## Proved
- build -Werror clean; `cerastes --selftest` 6011 passed; format.sh --check OK; vir-selftest 0 problems.
- t-files tests with prover: 38 passed, 0 failed (native-ok clang 7, GCC 3).
- scan.py of W's tests with frozen/s2, both libraries: 13,966 runs, 1 differs: vlibc/negative/string_src_cxx_strlen (its self-test option reads only the binary's own tree; PASS from s2-wt). 6 "bad headers" are differential/verifast files without expect lines.
- Audit programs: f1 refused (both libraries, also libc++ where compilers agree: the price of one rule); forms.cpp f50/f51 refused, f53 by the alignof sweep; w2, w3 (std::tuple<T> over deleted / defaulted special members) now also refused at the sizeof; orch/p, p2 unchanged.
## Rows for the check (finding 1; sketch: S/edg-backend-S2/sketch/library_class_layout_libstdcxx.cpp, rejected unsupported_expression @ L14, L20, run)
- `differ <that test> libstdc++ sizeof std::ranges::in_found_result<std::ranges::in_found_result<int*>>` and `... sizeof std::ranges::in_out_result<std::ranges::in_found_result<int*>, char>` (group `include <algorithm>`). alignof does not differ. Cerastes' value (clang's) still differs from g++'s, so both need the mark. The generator should nest each *_result in itself (S/audit-S/q2/rows-f1.txt).
## Not done / notes
- A decltype inside a template ARGUMENT (`sizeof(std::ranges::iterator_t<decltype(std::declval<V>())>)`, `remove_cvref_t<decltype(..)>`) is not on the chain and is accepted (the list is 0084 C9's matter).
- No new selftest rows (the driver selftest holds no encoder cases); tests are T's. No counsel call. Two prover runs of run_tests wrote W/build/vpr as any run does.
