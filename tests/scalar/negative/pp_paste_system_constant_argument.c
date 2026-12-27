// expect: rejected cerastes-ambiguous_source_text @ L12
// expect: rejected cerastes-ambiguous_source_text @ L17
// expect: rejected cerastes-ambiguous_source_text @ L22
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) the argument in a system macro's list is not one plain number (ASCII letters and digits after a digit): a name, two numbers with an operator, a number with a digit separator. Each condition is true in all three preprocessors (fail closed). A floating argument, or a suffix the constant cannot take, is no neighbour to test: the front end refuses such a constant in a condition by itself
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if SYSFIX_ARG_NAME == 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_ARG_SUM == 2  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if SYSFIX_ARG_SEPARATOR == 1000  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return SEEN_A + SEEN_B + SEEN_C;
}
