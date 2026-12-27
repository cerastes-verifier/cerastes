// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the contracts of `abs`, `labs` and `llabs` in vlibc's <stdlib.h>, and of `vlibc_abs`: the result is `j` or `-j`, and an argument one above the type's most negative value meets each `requires` (the platform's `[[const]]` on them is skipped by position, 0046 item 7)
// Pre-registered before any run of this file: verifies in both modes. The first draft called `abs(-2147483647)` in `lowest`: verified in c23, refused in c++20 (negative/abs_call_constant_cxx.cpp), so `lowest` takes the value as a parameter
#include <vlibc/stdlib.h>
#include <cerastes.h>

int magnitude(int v)
    CERASTES_REQUIRES(-100 <= v && v <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100 && (r == v || r == -v))
{
  return abs(v);
}

int lowest(int v)
    CERASTES_REQUIRES(v == -2147483647)
    CERASTES_ENSURES(r, r == 2147483647)
{
  return abs(v);
}

long magnitude_long(long v)
    CERASTES_REQUIRES(-9223372036854775807L <= v)
    CERASTES_ENSURES(r, 0 <= r)
{
  return labs(v);
}

long long magnitude_long_long(long long v)
    CERASTES_REQUIRES(-9223372036854775807LL <= v)
    CERASTES_ENSURES(r, 0 <= r)
{
  return llabs(v);
}

int magnitude_vlibc(int v)
    CERASTES_REQUIRES(-100 <= v && v <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  return vlibc_abs(v);
}
