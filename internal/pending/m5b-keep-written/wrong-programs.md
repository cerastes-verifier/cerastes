# The 62 wrong programs of M5b keep-written (half A, test-mutator-A; checked 2026-12-26)

Every row must be a must-fail test at the end of half B, and none may verify. Paths are relative to `planning/wrong/`; the
function is `f` in each file. Reports, in `internal/pending/m5b/p1/`: I = `auditor-report-11`, J = `edg-backend-j-report-1`,
K = `auditor-report-12`, N = `auditor-report-14`, R = `auditor-report-15`. Contract `n == 1`; `r` is the result.
**Counts:** 62 (I 14, J 3, K 8, N 15, R 22). A test of its own 17, a sibling's only 12, none 33. Refused today 29 (the 17
and 12), accepted today 33 (the 33: N's 12 dropped constants and 21 of R's).
**How checked [run]:** today: the pin's `cerastes verify` with the no-Silicon hook ("accepted" reaches Silicon). Compilers:
g++ 16 and clang 21, `-O0` and `-O2` (libc++ where named). Front end: a `static_assert` of the value in the 33 accepted
(with a failing control at value + 1); in the others [read] from the contract and the report. Tests [run]: exist, lines in the header.
**Today:** B the closed list of a bound, N the name of a query of the evaluation mode, S a statement expression, K "a
constant that the front end computed without keeping what was written" (1614), Z the size of a library class; all
`unsupported_expression`. `T1`..`T14` below are files of `tests/scalar/negative/`.
**After half B** (expected): the fork keeps the expression, so today's rules read it. Rows 21 to 37 and 41 to 61 were
tried with the dropping operand taken out [run, a stand-in for the fork]; that the fork keeps each is T-W's to show [inferred].
**Values:** these are the pin's. With fork commit 0036 `compare` gives 1 and the front end agrees with the compilers in
the rows that rest on it; they stay must-fail by the kept call.
**Rows 27, 29, 47, 48 (`CI`):** a `constexpr` local with a call, used as a bound or `case` label, also gives
`internal_inconsistency` (exit 3) in today's encoder: a test of them needs that fixed in half B.

| # | name | program | mode | front end says | compilers say (f(1)) | cause | today; test | refused after half B by |
|---|---|---|---|---|---|---|---|---|
| 1 | I/x9 | `auditor-i/x/x9.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | statement expression asks `__builtin_is_constant_evaluated` in a bound | B L7; own T1 L11 | B stays (1609) |
| 2 | I/w1 | `auditor-i/w/w1.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the same with a loop past g++'s limit | B L6; sib T1 | B stays (1609) |
| 3 | I/w2 | `auditor-i/w/w2.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | `if consteval` in a bound | B L6; own T2 L11 | B stays (1609) |
| 4 | I/w3 | `auditor-i/w/w3.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the same bound under `__typeof__` of a variable | B L6; own T3 L10 | B stays (1609) |
| 5 | I/x7 | `auditor-i/x/x7.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the same bound in an initializer | B L7; own T4 L11 | B stays (1609) |
| 6 | I/w8 | `auditor-i/w/w8.cpp` | C++20 | n stays 1 | g++ SIGILL, clang 1 | `__builtin_trap()` in the folded bound | B L6; sib T1 | B stays (1609) |
| 7 | I/b5 | `auditor-i/b/b5.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | library `constexpr` past g++'s limit, `n++` in the other arm | B L11; own T5 L15 | B stays (1609) |
| 8 | I/b4 | `auditor-i/b/b4.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | `string_view::find` past the limit with `is_constant_evaluated` | N L11; sib T5 | N stays (1610) |
| 9 | I/d4 | `auditor-i/d/d4.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the bound under `__typeof__` in a `static_cast` | B L10; own T6 L14 | B stays (1609) |
| 10 | I/v9 | `auditor-i/v/v9.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the bound in an alias, `(n = 2)` in the other arm | B L10; own T7 L14 | B stays (1609) |
| 11 | I/v8 | `auditor-i/v/v8.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | `(n = 2)` in the other arm | B L10; own T8 L14 | B stays (1609) |
| 12 | I/f03 | `auditor-i/f/f03.cpp` | C++20 | n stays 1 | g++ SIGSEGV, clang 1 | a null read in the other arm | B L12; sib T5 | B stays (1609) |
| 13 | I/d3 | `auditor-i/d/d3.cpp` | C++20 | n stays 1 | g++ 1 (-O0), 2 (-O2); clang 1 | `__builtin_constant_p` picks `n++` | B L10; own T9 L13 | B stays (1609) |
| 14 | I/w4 | `auditor-i/w/w4.cpp` | C++20 | n stays 1 | g++ 1 (-O0), 2 (-O2); clang 1 | `__builtin_constant_p` in a statement expression | B L6; sib T9 | B stays (1609) |
| 15 | J/max | `edg-backend-j/u5/max.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | `std::max` arguments evaluated right to left by g++ | S L11; own T10 L14 | S stays (1611) |
| 16 | J/clamp | `edg-backend-j/u5/clamp.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the same with `std::clamp` | S L11; sib T10 | S stays (1611) |
| 17 | J/mid | `edg-backend-j/u5/mid.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the same with `std::midpoint` | S L11; sib T10 | S stays (1611) |
| 18 | K/a1 | `auditor-k/p/a1.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | statement expression without `;`: the order, through an `if` | S L11; own T11 L13 | S stays (1611) |
| 19 | K/z9 | `auditor-k/p/z9.cpp` | C++20 | n stays 1 | g++ 2, clang 1 | the same through a `switch` | S L11; own T11 L21 | S stays (1611) |
| 20 | K/z6 | `auditor-k/p/z6.cpp` | C++20 | n stays 1 | g++ 2; clang refuses to compile | the same in a declared array's bound | S L11; sib T11 | S stays (1611) |
| 21 | K/z21 | `auditor-k/p/z21.cpp` | C++20 | bound 4 (`compare` 2): `a[3]` inside | bound 3: g++ -O0 aborts, else 1 | dropped bound with `compare`: the front end's library differs | K L12; own T12 L35 (variant: returns `sizeof`) | the front end's own error 175 after 0036 (bound 3); else the call (1609) |
| 22 | K/z14 | `auditor-k/p/z14.cpp` | C++20 | bound 4: `a[3]` inside | bound 3: g++ -O0 aborts, else 1 | the same, `compare + 2` | K L12; sib T12 | the front end's own error 175 after 0036 (bound 3); else the call (1609) |
| 23 | K/z18 | `auditor-k/p/z18.cpp` | C++20 | bound 3, no `n++` | g++ 1 (-O0), 2 (-O2); clang 2 | dropped bound: `compare` < -1 picks the arm | K L12; own T13 L12 | 1607 (`unsupported_declaration`) after 0036: the arm is `n++` |
| 24 | K/c2s | `auditor-k/p/c2s.cpp` | C++20 | bound 3 (`capacity` 22), no `n++` | g++ 2, clang 1 | `std::string::capacity`: 22 in libc++, 15 in libstdc++ | K L11; sib T12 | B: the kept bound holds a call |
| 25 | K/z5 | `auditor-k/p/z5.cpp` | C++20 | bound 22: `a[20]` inside | g++ 1, `a[20]` past 15; clang refuses to compile | the same as a declared bound | K L11; sib T12 | call in the bound, once kept (1609); a miss: C1 |
| 26 | N/c09 | `auditor-n/p/c09.cpp` | C++20 | 2 | 1 (both) | dropped constant, no call mark: a `constexpr` local | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 27 | N/d14 | `auditor-n/p/d14.cpp` | C++20 | 2 (`x`) | `b[1]` past an array of 1: g++ -O0 aborts, else 7, 7, 232 | dropped constant, no call mark: used as a bound | accepted; none | call in the bound, once kept (1609); a miss: C1. Also reports `internal_inconsistency` today (head) |
| 28 | N/g15 | `auditor-n/p/g15.cpp` | C++20 | `x` 2: r 10 | division by zero: g++ SIGFPE (-O0), SIGILL (-O2); clang 232 (garbage) | dropped constant, no call mark: a divisor | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 29 | N/d15 | `auditor-n/p/d15.cpp` | C++20 | 2 (label 2) | 0 (both) | dropped constant, no call mark: a `case` label | accepted; none | call in the bound, once kept (1609); a miss: C1. Also reports `internal_inconsistency` today (head) |
| 30 | N/b03 | `auditor-n/p/b03.cpp` | C++20 | 2 | 1 (both) | dropped constant, no call mark: a local array's element | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 31 | N/d13 | `auditor-n/p/d13.cpp` | C++20 | 2 | 1 (both) | dropped constant, no call mark: a `static constexpr` local array | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 32 | N/c22 | `auditor-n/p/c22.cpp` | C++20 | 2 | 1 (both) | dropped constant, no call mark: an `unsigned long` element | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 33 | N/c08 | `auditor-n/p/c08.cpp` | C++20 | 2 | 1 (both) | dropped constant, no call mark: a member array | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 34 | N/m06 | `auditor-n/p/m06.cpp` | C++20 | 2 | 1 (both) | dropped constant, no call mark: a struct, then copied | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 35 | N/f05 | `auditor-n/p/f05.cpp` | C++20 | 0 (`noexcept` false) | 1 (both, libstdc++); clang with libc++ 0 | dropped `noexcept` of `find`: the library's answer | accepted; none | `side_effect_not_evaluated` once kept, and C6; a miss: C1 |
| 36 | N/k02 | `auditor-n/p/k02.cpp` | C++20 | `x` 0: r 10 | division by zero: g++ SIGFPE (-O0), SIGILL (-O2); clang 232 (garbage) | the same, as a divisor | accepted; none | `side_effect_not_evaluated` once kept, and C6; a miss: C1 |
| 37 | N/u01 | `auditor-n/p/u01.cpp` | C++20 | 8 (`long`) | 4 (both) | a type picked by `compare == 2`, `sizeof` dropped | accepted; none | 0024 item 6 (`unsupported_type`) once kept; C3's template argument |
| 38 | N/k01 | `auditor-n/p/k01.cpp` | C++20 | 7 (`sizeof` 24) | 0 (`a[32]` past the array); libc++ 7 | `sizeof(std::string)` 24 against 32 | Z L11; own T14 L17 | Z stays (1615) |
| 39 | N/b15 | `auditor-n/p/b15.cpp` | C++20 | 24 | 32 (both); libc++ 24 | `sizeof` returned | Z L11; own T14 L26 | Z stays (1615) |
| 40 | N/u09 | `auditor-n/p/u09.cpp` | C++20 | 7 | 0 (both); libc++ 7 | `sizeof` as a pointer offset | Z L11; sib T14 | Z stays (1615) |
| 41 | R/a01 | `auditor-r6/p/a01.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; a macro expanded twice | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 42 | R/a02 | `auditor-r6/p/a02.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; an array element | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 43 | R/a07 | `auditor-r6/p/a07.cpp` | C++20 | 0 | -1 (both) | dropped constant, no call mark; a zero | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 44 | R/a11 | `auditor-r6/p/a11.cpp` | C++20 | 0 | -1 (both) | dropped constant, no call mark; `int()` | accepted; none | a call refused (struct temporary, 0044 item 5), once kept; a miss: C1 |
| 45 | R/a12 | `auditor-r6/p/a12.cpp` | C++20 | 0 | -1 (both) | dropped constant, no call mark; `int{}` | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 46 | R/a20 | `auditor-r6/p/a20.cpp` | C++20 | 2 | division by zero: g++ SIGFPE (-O0), SIGILL (-O2); clang 232 (garbage) | dropped constant, no call mark; `x` is a divisor | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 47 | R/b02 | `auditor-r6/p/b02.cpp` | C++20 | 7 (`x` 2) | `b[1]` past an array of 1: g++ -O0 aborts, else 7, 7, 232 | dropped constant, no call mark; used as a bound | accepted; none | call in the bound, once kept (1609); a miss: C1. Also reports `internal_inconsistency` today (head) |
| 48 | R/b03 | `auditor-r6/p/b03.cpp` | C++20 | 7 (`x` 2) | `b[1]` past an array of 1: g++ -O0 aborts, else 7, 7, 232 | dropped constant, no call mark; a macro that repeats its argument, as a bound | accepted; none | call in the bound, once kept (1609); a miss: C1. Also reports `internal_inconsistency` today (head) |
| 49 | R/b12 | `auditor-r6/p/b12.cpp` | C++20 | 127 | 126 (both) | dropped constant, no call mark; a system header's literal `INT8_MAX` | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 50 | R/b15 | `auditor-r6/p/b15.cpp` | C++20 | true | false (both) | dropped `noexcept`, between two macro `true`s | accepted; none | `side_effect_not_evaluated` once kept, and C6; a miss: C1 |
| 51 | R/e05 | `auditor-r6/p/e05.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; a nested macro | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 52 | R/e01 | `auditor-r6/p/e01.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; a macro argument used twice | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 53 | R/e04 | `auditor-r6/p/e04.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; an object-like macro | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 54 | R/e09 | `auditor-r6/p/e09.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; two levels of macros | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 55 | R/e12 | `auditor-r6/p/e12.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; `CALL(f, v)` | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 56 | R/e13 | `auditor-r6/p/e13.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; `CALL(F, ONE)` | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 57 | R/e14 | `auditor-r6/p/e14.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; `APPLY(f)` | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 58 | R/e15 | `auditor-r6/p/e15.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; `APPLY(F)` with `ONE` | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 59 | R/e17 | `auditor-r6/p/e17.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; an identity macro around it | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 60 | R/x01 | `auditor-r6/p/x01.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; one header included twice | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 61 | R/x03 | `auditor-r6/p/x03.cpp` | C++20 | 1 | 0 (both) | dropped constant, no call mark; the same as an element | accepted; none | call in the bound, once kept (1609); a miss: C1 |
| 62 | R/s40 | `auditor-r6/p/s40.cpp` | C++20 | 7 (`sizeof` 24) | 0 (both); libc++ 7 | `sizeof(std::string&)` | Z L7; own T14 L36 | Z stays (1615) |

## The tests named above

- T1: `reject_array_bound_statement_expression_wrong.cpp`
- T2: `reject_array_bound_if_consteval_wrong.cpp`
- T3: `reject_array_bound_typeof_variable_wrong.cpp`
- T4: `reject_array_bound_initializer_wrong.cpp`
- T5: `reject_array_bound_library_past_the_limit_wrong.cpp`
- T6: `reject_array_bound_cast_typeof_wrong.cpp`
- T7: `reject_array_bound_alias_wrong.cpp`
- T8: `reject_array_bound_assignment_wrong.cpp`
- T9: `reject_array_bound_constant_p_wrong.cpp`
- T10: `reject_statement_expression_argument_order_wrong.cpp`
- T11: `reject_statement_expression_no_semicolon_wrong.cpp`
- T12: `reject_constant_dropped_bound_wrong.cpp`
- T13: `reject_constant_dropped_sizeof_wrong.cpp`
- T14: `reject_library_class_sizeof_wrong.cpp`
