// expect: rejected cerastes-ambiguous_source_text @ L20
// expect: rejected cerastes-ambiguous_source_text @ L25
// expect: rejected cerastes-ambiguous_source_text @ L30
// expect: rejected cerastes-ambiguous_source_text @ L35
// expect: rejected cerastes-ambiguous_source_text @ L40
// expect: rejected cerastes-ambiguous_source_text @ L45
// expect: rejected cerastes-ambiguous_source_text @ L50
// expect: rejected cerastes-ambiguous_source_text @ L55
// expect: rejected cerastes-ambiguous_source_text @ L60
// expect: rejected cerastes-ambiguous_source_text @ L65
// expect: rejected cerastes-ambiguous_source_text @ L70
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) question 1713: a list in parentheses, and a macro written on the line, reach a paste only as a checked `n ## S`; before, both were accepted whatever the pasting macro did. Lists in parentheses: a paste onto the left of the parameter; something after the suffix; a use that another macro passes on; a constant macro that wraps another (GCC's freestanding `UINT64_C`); an argument of two numbers; a number with a suffix of its own. On the line: the wrapping macro; something after the suffix; digits pasted on; a number with a suffix of its own; a macro with one definition that pastes nothing and one that pastes a suffix. Each condition is true in all three preprocessors (fail closed)
// Pre-registered from record 0011 item 4 (f) as narrowed by question 1713, before the build with the narrowed rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if SYSFIX_PAREN_LEFT == 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_PAREN_PLUS == 5  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if SYSFIX_PAREN_PASSED == 5  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if SYSFIX_PAREN_WRAP == 5  // <- here
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if SYSFIX_PAREN_SUM == 2  // <- here
#define SEEN_E 1
#else
#define SEEN_E 0
#endif
#if SYSFIX_PAREN_SUFFIXED == 5  // <- here
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if SYSFIX_WRAP_C(5) == 5  // <- here
#define SEEN_G 1
#else
#define SEEN_G 0
#endif
#if SYSFIX_PLUS_C(5) == 5  // <- here
#define SEEN_H 1
#else
#define SEEN_H 0
#endif
#if SYSFIX_EIGHT_C(7) == 78  // <- here
#define SEEN_I 1
#else
#define SEEN_I 0
#endif
#if SYSFIX_IMAX_C(5u) == 5  // <- here
#define SEEN_J 1
#else
#define SEEN_J 0
#endif
#if SYSFIX_MIXED_C(5) == 5  // <- here
#define SEEN_K 1
#else
#define SEEN_K 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 11)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H + SEEN_I + SEEN_J + SEEN_K;
}
