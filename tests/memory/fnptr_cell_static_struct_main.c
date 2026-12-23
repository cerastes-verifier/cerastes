// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0041 item 3 over record 0076 item 9: a `static` structure local of `main`, which is entered once, keeps its initializer's callback
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>

typedef int step_fn(int x);

struct ops {
  step_fn *cb;
  int k;
};

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int main(void)
{
  static struct ops s = {inc, 0};
  CERASTES_CHECK(s.cb == inc);
  return s.cb(1) * 0;
}
