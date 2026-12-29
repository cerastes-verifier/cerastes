// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_x_limits.c
// Pins: the twin of config_differ_ordinary_x_limits: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <limits.h>

#define TYPES(X)                      \
  X(i8, SCHAR_MIN, SCHAR_MAX)         \
  X(i16, SHRT_MIN, SHRT_MAX)          \
  X(i32, INT_MIN, INT_MAX)
#define X(n, lo, hi)                                  \
  int fits_##n(long v)                                \
      CERASTES_ENSURES(r, r == (v >= lo && v <= hi))  \
  {                                                   \
    return v >= lo && v <= hi;                        \
  }
TYPES(X)
#undef X

int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  return fits_i8(3);  // <- fails
}
