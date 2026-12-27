// expect: error permission @ L38
// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_holder.c
// Pins: a callee that holds the block too keeps the share of the member: the holder cannot give it back at its `return`
// The callee is called in a loop: in the straight-line form Silicon's own check ends in exit 3 beside the `permission` (measured)
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

// It names the block too, and keeps the share of the member.
static int keep(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
{
  int u = A.m0;
  return u;
}

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1))
{
  int v = A.m0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_reads(p->m1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    int w = keep(p);
    v = w == 1 ? w : v;
    i = i + 1;
  }  // <- here
  return v;
}

int main(void)
{
  return 0;
}
