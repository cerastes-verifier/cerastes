// expect: error permission @ L33
// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_loop.c
// Pins: a callee in the loop body keeps the share of the member: the iteration ends without the permission it began with
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

// Another unit defines it: it keeps the share it is given.
void keep(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1));

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == 1)
{
  int v = A.m0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_reads(p->m1))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    keep(p);
    i = i + 1;
  }  // <- here
  return v;
}

int main(void)
{
  return 0;
}
