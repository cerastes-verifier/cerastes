// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: the empty initializer zeroes the member and a nested one, in both languages
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

struct outer {
  int n;
  struct ops in;
};

int use(int x)
{
  struct ops a = {};
  struct outer c = {};
  CERASTES_CHECK(a.cb == NULL && c.in.cb == NULL);
  a.cb = inc;
  return a.cb(x) > 0 && c.n == 0;
}
