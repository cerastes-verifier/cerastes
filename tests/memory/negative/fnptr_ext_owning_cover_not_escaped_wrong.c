// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_owning_cover_not_escaped.c
// Pins: record 0076 item 8: a wrong value of the covered structure is reported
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
  CERASTES_CHECK(p->n == 2);  // <- here
  return 0;
}
