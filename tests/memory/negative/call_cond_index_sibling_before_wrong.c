// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/call_cond_index_sibling_before.c
// Pins: record 0086 item 10 (b): element 0 is written only where c is 0
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct W
{
  int n;
  int m[2][2];
};

static int gi(struct W *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(r, cerastes_owns(*w) && w->n == 1 && r == 1)
{
  w->n = 1;
  return 1;
}

static int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int pass(int c)
{
  struct W v[2] = {};
  int r = one() + gi(&v[c ? 1 : 0]);
  CERASTES_CHECK(v[0].n == 1);
  return r;
}
