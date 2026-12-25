// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: questions 1703 and 1708: the limits of the real `<stdint.h>` stay usable in an `#if` line on every platform. glibc writes `(__UINT64_C(18446744073709551615))`, Apple `UINTMAX_C(18446744073709551615)` for `UINTMAX_MAX` and `INTMAX_MAX`: the number that a list hands to a constant macro is not counted by rule (d), and nothing else is left out. The constant macros of the header (`UINT64_C`, `INT64_C`, `UINT32_C`, `INT8_C`) written on the line stay usable too (question 1713: a paste is reached only as a checked `n ## S`). The twin: negative/pp_system_limits_ok_wrong.c
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: verifies.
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
    CERASTES_ENSURES(r, r == 8)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H;
}
