// expect: error postcondition @ L54
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/pp_system_limits_ok.c
// Pins: the twin of pp_system_limits_ok.c: the claim 7 would need one of the eight conditions over the limits and constant macros of `<stdint.h>` to take the other branch.
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error, `postcondition`, at the marked line.
#include <cerastes.h>
#include <stdint.h>

#if UINTMAX_MAX > 0
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if UINT64_MAX > 9223372036854775807
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if INTMAX_MAX > 0
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if SIZE_MAX > 0
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if UINT64_C(5) == 5
#define SEEN_E 1
#else
#define SEEN_E 0
#endif
#if INT64_C(7) == 7
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if UINT32_C(1) == 1
#define SEEN_G 1
#else
#define SEEN_G 0
#endif
#if INT8_C(1) == 1
#define SEEN_H 1
#else
#define SEEN_H 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 7)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H;  // <- here
}
