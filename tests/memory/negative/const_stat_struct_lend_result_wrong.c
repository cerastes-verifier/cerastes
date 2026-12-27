// expect: error check @ L41
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_result.c
// Pins: after the lend of the returned pointer the holder claims the value 8, where the callee wrote 7
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

static struct triple *same(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(r, cerastes_owns(p->m1) && r == p)
{
  return p;
}

static void set(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(cerastes_owns(p->m1) && p->m1 == 7)
{
  p->m1 = 7;
}

void holder(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(cerastes_owns(p->m1) && p->m1 == 7)
{
  int v = A.m0;
  if (v != 1) {
    return;
  }
  struct triple *r = same(p);
  set(r);
  CERASTES_CHECK(p->m1 == 8);  // <- here
}

int main(void)
{
  struct triple lo = {1, 2, 3};
  holder(&lo);
  CERASTES_CHECK(lo.m1 == 7);
  return lo.m1 - 7;
}
