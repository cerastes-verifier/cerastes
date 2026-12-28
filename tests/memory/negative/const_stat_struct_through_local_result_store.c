// expect: error permission @ L45
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_through_local.c
// Pins: a store through the result of a function that returned the block's address from a local: the block is never written
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {4, 5};

struct holds {
  const int *q;
};

const int *first(void)
{
  const int *p = &P.x;
  return p;
}

static const int *same(const int *a)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, cerastes_reads(*a) && r == a)
{
  const int *p = a;
  return p;
}

int holder(void)
    CERASTES_ENSURES(r, r == 8)
{
  const int *k = &P.x;
  const int *r = same(k);
  struct holds t = {NULL};
  const int *p = &P.x;
  t.q = p;
  int v = *r;
  int w = *t.q;
  CERASTES_CHECK(v == 4 && w == 4);
  *(int *)r = 1;  // <- here
  return v + w;
}

int main(void)
{
  int n = holder();
  CERASTES_CHECK(n == 8);
  return n - 8;
}
