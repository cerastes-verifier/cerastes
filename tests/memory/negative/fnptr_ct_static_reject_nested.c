// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_not_handed.c
// Pins: record 0076 item 8 (C) (M8) with a contract type: a handed-out `static` structure holds one of the type the method for the type returns: its result may be `&where()->in`, which the cover cannot say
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

struct outer *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;  // <- here
  return &s;
}

int take_pair(pair_fn *h)
    CERASTES_REQUIRES(h != NULL)
{
  struct pair *a = h();
  return a->a > 0;
}
