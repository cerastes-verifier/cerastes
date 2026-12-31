// expect: error unsequenced @ L48
// mode: c23, c++20
// twin: tests/memory/call_cond_index_store_clause.c
// Pins: record 0086 item 10 (b): the store is unsequenced with the call whose `requires` reads it; the clause row stands behind the store, so only the pair row reports it (Audit C's re-read)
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

static int pos(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

static int k7(struct S *w, const int *k, int x)
    CERASTES_REQUIRES(cerastes_owns(*w) && cerastes_reads(*k) && w->n == *k)
    CERASTES_ENSURES(r, cerastes_owns(*w) && cerastes_reads(*k) && r == x)
{
  return w->n == *k ? x : 0;
}

int pass(int c)
{
  struct S a[2] = {};
  a[0].n = 7;
  a[1].n = 7;
  int k = 0;
  int *q = &k;
  int r = k7(&a[c ? 1 : 0], q, h1()) + (k = 7) + pos((h2(), 1));
  return r > 100 ? 1 : 0;
}
