// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1021, conditions that neither wrap nor overflow stay accepted: character constants, an unevaluated `0u - 1` behind `0 &&` and in the arm of `?:` that is not taken, `defined`, `1 << 30`, `UINTMAX_MAX` of <stdint.h>, `__STDC_VERSION__`, `-1 < 0`. The twins: negative/pp_value_wraps_ok_wrong.c (a claim of another branch fails) and the rejected tests negative/pp_value_wraps_*.c
// Pre-registered from record 0022 (no wrapping) and question 1021 (the fork's diagnostic `pp_value_wraps`, raised to an error by `cerastes verify`), before the build with the new pin exists: verifies.
#include <cerastes.h>
#include <stdint.h>

#define X 'a'

#if 'a' == 97 && X == 'a'
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if 0 && (0u - 1 > 0)
#define SEEN_B 0
#else
#define SEEN_B 1
#endif
#if 1 ? 1 : 0u - 1
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if defined(X) && X == 97
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if (1 << 30) > 0
#define SEEN_E 1
#else
#define SEEN_E 0
#endif
#if UINTMAX_MAX > 0
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
#define SEEN_G 1
#else
#define SEEN_G 0
#endif
#if -1 < 0
#define SEEN_H 1
#else
#define SEEN_H 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 8)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H;
}
