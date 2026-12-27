// expect: error postcondition @ L105
// expect: native-ok
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: the twin of pp_paste_system_constant_use_ok.c: the claim 17 would need one of the conditions over the fixture's constants to take the other branch.
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error, `postcondition`, at the marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#define SYSFIX_CFG SYSFIX_UMAX
#include <sysfix_has_cfg.h>

#if SYSFIX_UMAX > 0
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_IMAX > 0
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if SYSFIX_SEVEN == 7
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if SYSFIX_SEVEN > 6 && SYSFIX_IMAX > SYSFIX_SIGNED_SEVEN
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if !SYSFIX_SEVEN
#define SEEN_E 0
#else
#define SEEN_E 1
#endif
#if -SYSFIX_SIGNED_SEVEN < 0
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if 0
#define SEEN_G 0
#elif SYSFIX_HEX == 31
#define SEEN_G 1
#else
#define SEEN_G 0
#endif
#if SYSFIX_BOTH == 2
#define SEEN_H 1
#else
#define SEEN_H 0
#endif
#if SYSFIX_U63 > 9223372036854775807 && SYSFIX_LLU == 3 && SYSFIX_TWODEF == 4
#define SEEN_I 1
#else
#define SEEN_I 0
#endif
#if SYSFIX_PD_MAX == SYSFIX_IMAX
#define SEEN_J 1
#else
#define SEEN_J 0
#endif
#if SYSFIX_PD_TWICE > 0
#define SEEN_K 1
#else
#define SEEN_K 0
#endif
#if SYSFIX_PD_MIN < 0
#define SEEN_L 1
#else
#define SEEN_L 0
#endif
#if SYSFIX_PLAIN == 7
#define SEEN_M 1
#else
#define SEEN_M 0
#endif
#if SYSFIX_UL_PAREN > 0
#define SEEN_N 1
#else
#define SEEN_N 0
#endif
#if SYSFIX_UL_GROUPED > 0 && SYSFIX_UL_SIGNED > 0
#define SEEN_O 1
#else
#define SEEN_O 0
#endif
#if SYSFIX_PAREN_TWO == 11
#define SEEN_P 1
#else
#define SEEN_P 0
#endif
#if SYSFIX_UMAX_C(5) == 5 && SYSFIX_IMAX_C(6) == 6 && SYSFIX_TWODEF_C(4) == 4 && SYSFIX_LLU_C(3) == 3
#define SEEN_Q 1
#else
#define SEEN_Q 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 17)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H + SEEN_I + SEEN_J + SEEN_K + SEEN_L + SEEN_M + SEEN_N + SEEN_O + SEEN_P + SEEN_Q + SYSFIX_CFG_SEEN;  // <- here
}
