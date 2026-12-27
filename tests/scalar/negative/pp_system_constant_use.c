// expect: rejected cerastes-ambiguous_source_text @ L16
// expect: rejected cerastes-ambiguous_source_text @ L21
// expect: rejected cerastes-ambiguous_source_text @ L26
// expect: rejected cerastes-ambiguous_source_text @ L31
// expect: rejected cerastes-ambiguous_source_text @ L36
// expect: rejected cerastes-ambiguous_source_text @ L41
// expect: rejected cerastes-ambiguous_source_text @ L46
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (d) question 1708: the number of a use `M(n)` of a known constant macro in a system list is left uncounted only where every expansion reads the use as that use. Counted: the use is the argument of a macro that pastes text onto the constant macro's name (`SYSFIX_APART`); the name is an operand of a `##` in the list; the name is a parameter of the list's own macro, directly on the line and through a list in parentheses; and, fail closed, the use is the argument of a macro that only passes it on; and a reached list is not balanced, so that the parentheses of the pasting macro's call stand in no list's own text (`SYSFIX_SPLIT`, and `SYSFIX_SPLIT_PASSED`, where no other macro pastes). GCC and Clang take every one false but `SYSFIX_PASSED` and `SYSFIX_SPLIT_PASSED` (the number arrives without its suffix in the others, and with it in these two)
// Pre-registered from record 0011 item 4 (d) as amended by question 1708, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if SYSFIX_APART  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_PASTED_USE  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if SYSFIX_SHADOWED  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if SYSFIX_SHADOW(SYSFIX_ID2)  // <- here
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if SYSFIX_PASSED  // <- here
#define SEEN_E 1
#else
#define SEEN_E 0
#endif
#if SYSFIX_SPLIT  // <- here
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if SYSFIX_SPLIT_PASSED  // <- here
#define SEEN_G 1
#else
#define SEEN_G 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 7)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G;
}
