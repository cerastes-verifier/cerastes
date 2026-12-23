// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 3: `==` and `!=` between two pointer values of one type
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int same(int (*f)(int), int (*g)(int))
    CERASTES_REQUIRES(f == g)
    CERASTES_ENSURES(r, r == 1)
{
  return f == g;
}

int differ(int (*f)(int), int (*g)(int))
    CERASTES_REQUIRES(f != g)
    CERASTES_ENSURES(r, r == 1)
{
  return f != g;
}
