// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the covered shape with an owner that is not escaped, beside a call through a pointer: accepted, and the value is kept across the call
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static struct buf* where(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;
  f(1);
  return &s;
}

int main(void)
{
  struct buf* p = where(inc);
  p->n = 1;
  int (*g)(int) = inc;
  g(1);
  CERASTES_CHECK(p->n == 1);
  return 0;
}
