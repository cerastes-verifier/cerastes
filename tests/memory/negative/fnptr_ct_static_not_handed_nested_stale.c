// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_not_handed_nested.c
// Pins: record 0076 item 8 with a contract type: a `static` structure with a nested one that nobody hands out is still unknown after a call through the pointer in its exported owner (a value written before the call)
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  int a;
  int b;
};

struct outer
{
  struct pair in;
  int k;
};

typedef struct pair *pair_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int take_pair(pair_fn *h, int x)
    CERASTES_REQUIRES(h != NULL)
{
  static struct outer s;
  s.in.a = x;
  struct pair *a = h();
  a->a = 1;
  CERASTES_CHECK(s.in.a == x);  // <- here
  return s.in.a < 0;
}
