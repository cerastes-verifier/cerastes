// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 6: a `bool (*)(int)` pointer: the result is used as a condition
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

bool is_zero(int x)
{
  return x == 0;
}

int count_one(bool (*pred)(int), int x)
    CERASTES_REQUIRES(pred != NULL)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  if (pred(x)) {
    return 1;
  }
  return 0;
}

int use(int x)
{
  return count_one(is_zero, x);
}
