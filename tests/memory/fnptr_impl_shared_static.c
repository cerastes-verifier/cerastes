// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 7: three implementers and the functions that call them reach one `static` local through a helper: the implicit atoms are a set
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int shared(void)
{
  static int n = 0;
  n = n < 9 ? n + 1 : 0;
  return n;
}

int first(int x)
{
  (void)x;
  return shared();
}

int second(int x)
{
  return x > 0 ? shared() : 0;
}

int run(int (*f)(int))
    CERASTES_REQUIRES(f == first || f == second)
{
  return f(1);
}
