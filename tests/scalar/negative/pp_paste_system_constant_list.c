// expect: rejected cerastes-ambiguous_source_text @ L13
// expect: rejected cerastes-ambiguous_source_text @ L18
// expect: rejected cerastes-ambiguous_source_text @ L23
// expect: rejected cerastes-ambiguous_source_text @ L28
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) a system macro whose replacement list is of no accepted shape stays refused in an `#if` line: a sign before the use, an operator after it, two uses, and a name whose first definition, since removed by `#undef`, is of no shape. Each condition is true in all three preprocessors (fail closed)
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if SYSFIX_SIGN_BEFORE < 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_TEXT_AFTER == 6  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if SYSFIX_TWO_USES == 11  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if SYSFIX_TWICE == 5  // <- here
#define SEEN_D 1
#else
#define SEEN_D 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D;
}
