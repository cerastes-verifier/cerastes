# il-analyst report 1 (session b1, 2026-12-27)

Counsel calls: none. No Silicon run. No repository file changed outside build/.../b1. Causes: ../step0/causes.md.

## Wrong causes (details and evidence: causes.md)
1. const_stat_reject_constant_dropped: 0035 AND 0036 (guess 0036 alone).
2. reject_constant_dropped_bound_wrong: 0035 (adds errors, exit 3) then 0036 (guess 0036 alone).
3. reject_constant_dropped_sizeof_wrong: the new error is 0036's (guess 0035).
4. 62-wrong row 23 (K/z18): 0036 (guess 0035/0044).
5. Probe guesses "0035 / 0044": newly refused 137 are 0035, 4 are 0044; exit 2 -> 3 (x1, y1) is 0035.
The rest of tables (i)-(iii) is confirmed, the pragma message included.

## The 141 by what the tip IL holds (user functions; ilx-nr.jsonl)
| n | the tip adds | commit |
|---|---|---|
| 120 | string_view member call (find/compare) under sizeof in a kept constant expression | 0035 |
| 13 | the same with noexcept | 0035 |
| 4 | the same with noexcept, no sizeof (r6/b06, b07, b08, b15) | 0035 |
| 4 | enk_c11_generic kept under an enumerator constant (t29, g2, h1, h2) | 0044 |
Finer (exact set of node kinds) there are 40 sets, 35 with fewer than three probes; those were looked at through their
source line and refusing rule (table below and nrmsgs.json), not node by node.

## Correct programs newly refused (claim run with main, g++-16/libstdc++ and clang++-21/libc++, as the front end uses)
claims.tsv: 89 false under both (wrong programs); 24 true under both; the rest true under one compiler only; t29 has no claim.
- **Ordinary source**: tables/f3/g2.c (C _Generic selecting an enumerator, 0044, question 2013); t29.cpp (same in C++,
  no contract); h1.c is true under clang only (bit-field in _Generic).
- **Auditor devices** (the other 23 true under both): each carries a call inside sizeof/noexcept, mostly
  `sizeof(std::string_view("").find('a'))`, written so that the pin's front end drops the expression. The tip keeps it
  and the ordinary rules apply (side_effect_not_evaluated, decision 0020, then others). Control: the same forms written
  plainly (real/r1..r11.cpp) give the SAME result at pin and tip (r2, r3, r8 refused by both, r1, r5 refused by both,
  r4, r6, r9 reach the prover at both). So no plain form tried is newly refused.
- **Exit 3 on correct-under-clang programs**: auditor-n/d14, r6/b02, b03, open-1616/d14 (and d15, d18 among the refused)
  end at the tip in internal_inconsistency "an expression with a side effect would be encoded twice (decision 0020
  item 10)", where the pin reached the prover. Fail-closed, but an internal error.
- Whether the pin would have PROVED these claims is not shown (pin "accepted" = reached the prover; no Silicon).

| probe | ENSURES | true under | body of f | refusing rule(s) at the tip |
|---|---|---|---|---|
| auditor-n/c23.cpp | `r == -56` | both | `constexpr int a[1] = {(signed char)200 + MIX}; return a[0];` | side_effect_not_evaluated |
| auditor-n/c24.cpp | `r == 3` | both | `constexpr int a[1] = {(int)4000000000u + MIX}; return a[0] == -294967296 ? 3 : 0;` | side_effect_not_evaluated |
| auditor-n/d26.cpp | `r == 4` | both | `constexpr int x = (int)alignof(int[DIFF]) + MIX; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/f10.cpp | `r == 2` | both | `constexpr int x = std::is_same_v<int, long> + MIX + 2; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/f11.cpp | `r == 0` | both | `constexpr int x = (std::is_trivially_copyable_v<std::pair<int, int>> ? 1 : 0) + MIX; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/f13.cpp | `r == 1` | both | `constexpr int x = (int)noexcept(n) + MIX; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/f15.cpp | `r == 12` | both | `constexpr int x = (int)sizeof(n = 3) + (int)sizeof(std::string_view("").find('a')); return x;` | side_effect_not_evaluated |
| auditor-n/f16.cpp | `r == 8` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) + 0; return x;` | side_effect_not_evaluated |
| auditor-n/f17.cpp | `r == 9` | both | `constexpr int x = 1 + (int)sizeof(std::string_view("").find('a')); return x;` | side_effect_not_evaluated |
| auditor-n/f18.cpp | `r == 2` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) / 4; return x;` | side_effect_not_evaluated |
| auditor-n/g09.cpp | `r == 2` | both | `constexpr int x = SZ; CERASTES_CHECK(x == 2); return 2;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/g12.cpp | `r == 2` | both | `constexpr int x = SZ; return n << (x * 16 - 1) == 0 ? 1 : 2;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/k09.cpp | `r == 3` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + (n, 3); return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/k10.cpp | `r == 3` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + (true ? 3 : throw 1); return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/k11.cpp | `r == 3` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + (1 << 31 < 0 ? 3 : 4); return x;` | side_effect_not_evaluated |
| auditor-n/k12.cpp | `r == 31` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + __builtin_clz(1) ; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/k16.cpp | `r == 0` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + __is_trivially_copyable(std::pair<int, int>) + __has_unique_object_representations(std::string); return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/k20.cpp | `r == 11` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + (int)sizeof(__PRETTY_FUNCTION__); return x;` | side_effect_not_evaluated, unsupported_type |
| auditor-n/m01.cpp | `r == 9` | both | `constexpr int x = (int)sizeof(std::string_view("").find('a')) + kk[0]; return x;` ; constexpr int kk[1] = {1}; | side_effect_not_evaluated |
| auditor-n/m02.cpp | `r == -56` | both | `constexpr int x = 0 * (int)sizeof(std::string_view("").find('a')) + (signed char)200; return x;` | side_effect_not_evaluated |
| auditor-n/m03.cpp | `r == -294967296` | both | `constexpr int x = 0 * (int)sizeof(std::string_view("").find('a')) + (int)4000000000u; return x;` | side_effect_not_evaluated |
| auditor-n/m04.cpp | `r == 1` | both | `constexpr unsigned x = 0 * (int)sizeof(std::string_view("").find('a')) + 5u - 6u; return x > 5u ? 1 : 0;` | side_effect_not_evaluated |
| auditor-n/m05.cpp | `r == 2` | both | `constexpr int x = 0 * (int)sizeof(std::string_view("").find('a')) + (true + true); return x;` | side_effect_not_evaluated |
| tables/f3/g2.c | `r == 2` | both | `return _Generic(n, int: B, default: A);` | unsupported_expression |
| auditor-n/c19.cpp | `r == 24` | clang | `constexpr int a[1] = {(int)sizeof(std::string) + MIX}; return a[0];` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/d14.cpp | `r == 7` | clang | `constexpr int x = SZ; int b[x] = {}; b[1] = 7; return b[1];` | internal_inconsistency, side_effect_not_evaluated, unsupported_expression |
| auditor-n/f02.cpp | `r == 0` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + MIX; return x;` | side_effect_not_evaluated |
| auditor-n/f04.cpp | `r == 0` | clang | `constexpr int x = noexcept(std::string_view("")) + MIX; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-n/f05.cpp | `r == 0` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return x;` | side_effect_not_evaluated |
| auditor-n/f09.cpp | `r == 8` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + (int)sizeof(std::string_view("").find('a')); return x;` | side_effect_not_evaluated |
| auditor-n/g13.cpp | `r == 7` | clang | `constexpr int x = NX; return 7 / (1 - x);` | side_effect_not_evaluated |
| auditor-n/k02.cpp | `r == 10` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return 10 / (1 - x);` | side_effect_not_evaluated |
| auditor-n/k05.cpp | `r == 0` | clang | `constexpr int a[2] = {(int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int), 1}; return a[0];` | side_effect_not_evaluated |
| auditor-n/k17.cpp | `r == 0` | clang | `constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + (int)std::is_nothrow_constructible_v<std::string_view, const char*>; return x;` | side_effect_not_evaluated, unsupported_expression |
| auditor-r6/b02.cpp | `r == 7` | clang | `constexpr int x = TWO + (SZ - 2) + MIX * TWO; int b[x] = {}; b[1] = 7; return b[1];` | internal_inconsistency, side_effect_not_evaluated, unsupported_expression |
| auditor-r6/b03.cpp | `r == 7` | clang | `constexpr int x = F(2); int b[x] = {}; b[1] = 7; return b[1];` | internal_inconsistency, side_effect_not_evaluated, unsupported_expression |
| auditor-r6/b06.cpp | `r == 1` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + ONE; return x;` | side_effect_not_evaluated |
| auditor-r6/b07.cpp | `r == 1` | clang | `constexpr int x = N1 - (int)noexcept(std::string_view("").find('a')) * N1; return x;` | side_effect_not_evaluated |
| auditor-r6/b08.cpp | `r == 1` | clang | `constexpr int x = ONE - (int)noexcept(std::string_view("").find('a')) * ONE; return x;` | side_effect_not_evaluated |
| auditor-r6/b15.cpp | `r == 1` | clang | `constexpr bool x = T1 != N2 && T1; return x;` | side_effect_not_evaluated |
| auditor-r6/c15.cpp | `r == 0` | clang | `constexpr long a[2] = {NZ + 0 * (int)sizeof(int), {}}; return (int)a[0];` | side_effect_not_evaluated |
| auditor-r6/c16.cpp | `r == 0` | clang | `constexpr bool a = NZ + 0 * (int)sizeof(int); return a;` | side_effect_not_evaluated |
| m5b/p1/probes/f05.cpp | `r == 0` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return x;` | side_effect_not_evaluated |
| m5b/p1/probes/open-1616/d14.cpp | `r == 7` | clang | `constexpr int x = SZ; int b[x] = {}; b[1] = 7; return b[1];` | internal_inconsistency, side_effect_not_evaluated, unsupported_expression |
| m5b/p1/probes/open-1616/f05.cpp | `r == 0` | clang | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return x;` | side_effect_not_evaluated |
| tables/f3/h1.c | `r == 2` | clang | `return _Generic(((struct iphdr *)0)->ihl, unsigned int: B, default: A);` | unsupported_expression |
| auditor-n/c20.cpp | `r == 3` | g++ | `constexpr int a[1] = {INT_MIN % -1 + 3 + MIX}; return a[0];` | side_effect_not_evaluated |

## Not looked at
diag/text probe rows' attribution; 0037 against 0038 against 0039 for the 7 exit rows; node-by-node IL of the 35 small
sets; the two readings re-run; the pin's Viper for the true claims; g++ is 16 (-std=c++20), no other version.
