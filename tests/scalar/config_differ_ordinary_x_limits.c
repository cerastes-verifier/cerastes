// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: an X-macro table of limits, expanded by a macro that is itself called `X` and pastes the function's name.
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
    CERASTES_ENSURES(r, r == 1)
{
  return fits_i8(3);  // <- fails
}
