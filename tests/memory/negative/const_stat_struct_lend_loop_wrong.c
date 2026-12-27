// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_loop.c
// Pins: after the loop the holder claims that the value read in it is not the member
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == 1)
{
  int v = A.m0;
  int i = 0;
  int w = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_reads(p->m1) && (i == 0 || w == p->m1))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    w = p->m1;
    i = i + 1;
  }
  CERASTES_CHECK(w != p->m1);  // <- here
  return w == p->m1 ? v : 0;
}

int main(void)
{
  const struct triple lo = {1, 2, 3};
  int r = holder(&lo);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
