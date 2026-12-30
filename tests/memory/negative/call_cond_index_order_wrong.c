// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/call_cond_index_order.c
// Pins: record 0086 item 10 (b): the wrong twin of the order case
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct S
{
  int n;
  int m[2];
};

static int h1(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int h2(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int gs(struct S *w, int x)
    CERASTES_REQUIRES(cerastes_owns(*w) && w != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*w) && r == x)
{
  (void)w;
  return x;
}

int pass(int c)
{
  struct S v[2] = {};
  struct S u[2] = {};
  int r = gs(&v[c ? 1 : 0], h1()) + gs(&u[c ? 1 : 0], (h2(), 1));
  CERASTES_CHECK(r == 3);
  return r;
}
