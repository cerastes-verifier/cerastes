// expect: rejected cerastes-ambiguous_source_text @ L14
// expect: rejected cerastes-ambiguous_source_text @ L19
// expect: rejected cerastes-ambiguous_source_text @ L24
// expect: rejected cerastes-ambiguous_source_text @ L29
// expect: rejected cerastes-ambiguous_source_text @ L34
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_limits_ok.c
// Pins: (d) question 1708: a constant from 2^63 on without a `u` in a system header's list is counted where no known constant macro takes it as its number: a bare one, one in parentheses, one in parentheses around a signed suffix pasted on, one of two arguments, one inside a larger argument. GCC and Clang read each as unsigned and take every condition false (with a warning); before the change the front end took them true without a word, so that cerastes verified a `return` of 1 where the built program returns 0 (the probe of question 1708, both modes)
// Pre-registered from record 0011 item 4 (d) as amended by question 1708, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if -1 < SYSFIX_BIG  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if -1 < SYSFIX_BIG_PAREN  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if -1 < SYSFIX_BIG_PASTED  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if -1 < SYSFIX_BIG_SECOND  // <- here
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if -1 < SYSFIX_BIG_INNER  // <- here
#define SEEN_E 1
#else
#define SEEN_E 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E;
}
