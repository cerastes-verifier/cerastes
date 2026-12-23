// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a member of an automatic structure, filled by a list, a designated list and an assignment (each a conversion site), then called without a null test
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int use(int x)
{
  struct ops a = {inc, 0};
  struct ops b = {.cb = &dec, .k = 1};
  int r = a.cb(x) > 0;
  r += b.cb(x) > 0;
  a.cb = dec;
  r += a.cb(x) > 0;
  CERASTES_CHECK(a.cb == b.cb && b.k == 1);
  return r > 0 && a.k == 0;
}
