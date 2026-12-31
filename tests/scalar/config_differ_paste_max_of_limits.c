// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6): `MAX(INT64_MAX, INT_MAX)` is read: the system's constant macro pastes a suffix.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <limits.h>
#include <stdint.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

long long largest(void)
    CERASTES_ENSURES(r, r == INT64_MAX)
{
  long long widest = MAX(INT64_MAX, INT_MAX);
  return widest;  // <- fails
}

int main(void)
{
  return 0;
}
