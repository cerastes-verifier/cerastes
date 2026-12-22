// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (A) to (C) with contract types: a `static` structure with a nested one that nobody hands out, beside the method for a type whose output is the nested structure's type: accepted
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
  struct pair *a = h();
  s.in.a = x;
  a->a = 1;
  CERASTES_CHECK(s.in.a == x);
  return s.in.a < 0;
}
