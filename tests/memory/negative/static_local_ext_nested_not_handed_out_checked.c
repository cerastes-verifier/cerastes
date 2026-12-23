// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_not_handed_out.c
// Pins: record 0076 item 8: the declared-only function carries `s`'s atom, so the value set before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

struct buf
{
  int n;
  int m;
};

struct outer
{
  struct buf in;
  int k;
};

struct buf* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(int x)
{
  static struct outer s;
  s.in.n = x;
  struct buf* a = get();
  a->n = 1;
  CERASTES_CHECK(s.in.n == x);  // <- here
  return s.in.n < 0;
}
