// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4: `?:` arms of compatible function types (`int (int)` and `int (const int)`: the front end casts an arm), on each side
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int keep(const int x)
{
  return x;
}

int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : keep;
  int (*q)(int) = c != 0 ? keep : inc;
  CERASTES_CHECK(p == inc || p == keep);
  CERASTES_CHECK(q == inc || q == keep);
  int a = p(x);
  return q(a);
}
