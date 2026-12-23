// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 with record 0041 item 12: a `static` local, with and without an initializer; its value is unknown on each entry, so it is tested before it is called; the owner has internal linkage and is not converted, so the calls through `p` leave `q` known (record 0076 item 8)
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

static int step(int x)
{
  static int (*p)(int) = inc;
  static int (*q)(int);
  if (p == NULL) {
    p = dec;
  }
  if (q == NULL) {
    q = dec;
  }
  return p(x) + q(x) * 0;
}

int main(void)
{
  return step(1) > 0;
}
