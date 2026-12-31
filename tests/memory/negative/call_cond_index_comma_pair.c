// expect: error unsequenced @ L46
// expect: error unsequenced @ L53
// mode: c23, c++20
// twin: tests/memory/call_cond_index_comma.c
// Pins: record 0086 item 10 (b): a store beside the call that may hold its target, and two calls on one element that the conditional may choose: still `unsequenced`
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct W
{
  int n;
  int m[2][2];
};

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

static int gs(struct S *w, int x)
    CERASTES_REQUIRES(cerastes_owns(*w) && w->n == 0)
    CERASTES_ENSURES(r, cerastes_owns(*w) && r == x && w->n == 0)
{
  return x + w->n;
}

static int gw(struct W *w, int x)
    CERASTES_REQUIRES(cerastes_owns(*w) && w->n == 0)
    CERASTES_ENSURES(r, cerastes_owns(*w) && r == x && w->n == 0)
{
  return x + w->n;
}

int store(int c)
{
  struct S a[2] = {};
  struct W b[2] = {};
  int r = (h1(), gs(&a[c ? 1 : 0], 1)) + (a[0].m[1] = 0) + gw(&b[c ? 1 : 0], 0);
  return r;
}

int calls(int c)
{
  struct W a[2] = {};
  int r = (h1(), gw(&a[c ? 1 : 0], 1)) + gw(&a[1], 1);
  return r;
}
