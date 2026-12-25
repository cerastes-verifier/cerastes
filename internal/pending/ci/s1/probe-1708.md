Probe of question 1708 (tests agent, CI side session, 2026-12-25)

ANSWER: yes. For all three probe macros `cerastes verify` verifies `r == 1` (it takes the branch `-1 < N` true) and GCC and
Clang build a program that returns 0. All [R].

Binary: build/cerastes sha256 e1a723bac8e6a276219b6908a3ebcfeef13877a3ed413cd19c5ceb2dbc7dca6a (14:23, the build before Part F's
code change; edg-backend-state.md still said "baseline started ... no src/ change yet"). Not yet repeated on the new binary.

Header, in scripts/testdata/system_fixture/include/ as sysfix_probe1708.h, REMOVED after the probe:

    #define SYSFIX_BIG 9223372036854775808
    #define SYSFIX_BIG_PAREN (9223372036854775808)
    #define SYSFIX_SL_C(c) c ## L
    #define SYSFIX_BIG_PASTED (SYSFIX_SL_C(18446744073709551615))

Program, one per macro M and per claim r in {1, 0} (files build/ci/s1/tests/probe1708/<M>.r<r>.c):

    #include <cerastes.h>
    #include <sysfix_probe1708.h>
    #if -1 < M
    #define SEEN 1
    #else
    #define SEEN 0
    #endif

    int f(void)
        CERASTES_ENSURES(r, r == <r>)
    {
      return SEEN;
    }

cerastes verify <file> --std=c23|c++20 --cerastes_verify_selftest=system_fixture (probe1708/cerastes.log):

| M | claim | c23 | c++20 |
|---|---|---|---|
| SYSFIX_BIG | r == 1 | exit 0, verified | exit 0, verified |
| SYSFIX_BIG | r == 0 | exit 1, postcondition L12 | exit 1, postcondition L12 |
| SYSFIX_BIG_PAREN | r == 1 | exit 0, verified | exit 0, verified |
| SYSFIX_BIG_PAREN | r == 0 | exit 1, postcondition L12 | exit 1, postcondition L12 |
| SYSFIX_BIG_PASTED | r == 1 | exit 0, verified | exit 0, verified |
| SYSFIX_BIG_PASTED | r == 0 | exit 1, postcondition L12 | exit 1, postcondition L12 |

No refusal and no warning from cerastes.

Compilers, `-isystem` on the fixture directory (probe1708/compilers.log): gcc 15.2.0 and gcc-16 with -std=c23, g++ and g++-16 with
-std=c++20, clang/clang++ 21.1.8. All three macros, all six compilers: `-E` shows SEEN = 0, and the built binary
(-Wall -Wextra, a main that prints f()) prints `f() = 0`.

They compile, with warnings in the PROGRAM's file at the `#if` line (the system header does not silence them):
- GCC: "integer constant is so large that it is unsigned" (on -E and on compile, without any -W option being needed); with
  -Wall -Wextra also "the left operand of '<' changes sign when promoted";
- Clang: "integer literal is too large to be represented in a signed integer type, interpreting as unsigned
  [-Wimplicitly-unsigned-literal]" and "left side of operator converted from negative value to unsigned: -1 to
  18446744073709551615".

Note: SYSFIX_BIG and SYSFIX_BIG_PAREN need no paste at all, and SYSFIX_BIG_PASTED is the parenthesized form that rule (f)
already accepted before the widening: none of the three depends on Part F's new form.
