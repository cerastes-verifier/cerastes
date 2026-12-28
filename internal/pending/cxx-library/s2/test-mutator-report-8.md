# test-mutator (fourth instance), report 8: rule (6) (for C3); Audit X2 and X1 tests (for C2, written, awaiting builds)
Lists: S/test-mutator4/c3-files.txt (36, config_differ_*, moved out of c2), c2-files.txt (70). --check-headers 15899/15899.
## Rule (6), tests/scalar/config_differ_*: done
frozen/x3: 94 passed, 0 failed; --stdlib=libc++: 1 passed. With frozen/x2 all 30 must-fail runs VERIFY.
Compilers on the must-fail programs (claim): size_t_defined (2): gcc-16/g++-16 1, clang-21/clang++-21 2. mm_round_mask (2): 1, 2.
bit_pku (4): 8, 8, 4, 4. atomic_char8 (2, C): gcc 1, clang 1 (as C++20: 2, 2). cpp_constexpr (2): 1, 1. concepts_in_code (2): g++ 2,
clang++ 1. toupper_ifdef (5), htonl_ifdef (1): at -O0 as claimed; at -O2 htonl 2, toupper reads outside (gcc-16 1, clang-21 232).
paste_char_max, int_max, unparen, predefined, finished_by_text (1): gcc/g++ 2, clang 1. paste_digit, applied, alias, object_alias,
climits (1): gcc/g++ 0, clang 1. Verified (+`_wrong`): _Bool in C, __cpp_concepts in #if, ATOMIC_INT_LOCK_FREE == 2, <ctype.h> with a
local `toupper`, DECL(1, INT_MAX), MAX(INT64_MAX, INT_MAX), assert(x < INT_MAX), own INT_MAX, `##__VA_ARGS__` logging macro.
Nothing pins what x3-fix.md changes. Seen, older than (6): identifiers `f`, `m`, `a` beside a paste (INT64_MAX) are refused ("ffma").
## Audit X2, tests/scalar/noreturn_gnu_type_audit2_*: written, pre-registered, F's build NOT RUN
Must fail y2 w1 w9 v6 t6 v1: each `main` returns 0 with g++-16/g++, 1 with clang++-21; all 6 verify with frozen/c1d and x2.
Must verify z1 z2 z5 m7 (+`_wrong`): pass with frozen/c1d (older rules allow all four); x2 refuses all four. No verified test of mine
holds sizeof(err) or decltype(err).
## Audit X1, tests/vlibc/header_name_build_line_*: written, pre-registered, D's build NOT RUN
Must fail l2 (build_only, tied to libstdc++), l16 (both), l5 (in_header, tied): all compilers return 7, claim 1; all verify with
frozen/c1d and W's build of 16:19 (so today's gate does not report l16 either). Verified: l7 with a function to prove (+`_wrong`).
