// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_owns.c
// Pins: after the two lends the holder claims that the member is still 0
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

static int get(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == p->m1)
{
  return p->m1;
}

static void set(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(cerastes_owns(p->m1) && p->m1 == 7)
{
  p->m1 = 7;
}

static void lender(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(cerastes_owns(p->m1) && p->m1 == 7)
{
  int v = A.m0;
  set(p);
  int w = get(p);
  CERASTES_CHECK(w == 0);  // <- here
  if (w != 7 || v != 1) {
    return;
  }
}

int main(void)
{
  struct triple t = {0, 0, 0};
  lender(&t);
  CERASTES_CHECK(t.m1 == 7);
  return t.m1 - 7;
}
