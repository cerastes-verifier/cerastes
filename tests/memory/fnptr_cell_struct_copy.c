// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: structure copy at initialization and by assignment moves the member's value; a later write of the source does not move the copy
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
  struct ops b = a;
  struct ops c = {dec, 1};
  c = a;
  CERASTES_CHECK(b.cb == a.cb && c.cb == a.cb && c.k == 0);
  a.cb = NULL;
  int r = b.cb(x) > 0;
  r += c.cb(x) > 0;
  CERASTES_CHECK(a.cb == NULL && b.cb != NULL);
  return r + b.k;
}
