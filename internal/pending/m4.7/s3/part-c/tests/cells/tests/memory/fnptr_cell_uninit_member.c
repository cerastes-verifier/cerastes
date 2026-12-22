// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a member written on every path before it is read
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

int use(bool flag, int x)
{
  struct ops a;
  if (flag) {
    a.cb = inc;
  } else {
    a.cb = NULL;
  }
  a.k = x;
  return a.cb != NULL ? a.cb(a.k) > 0 : 0;
}
