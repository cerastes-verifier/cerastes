// expect: error permission @ L38
// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_other.c
// Pins: the callee keeps the share of the member, which the holder lends with its own amount: the holder cannot give it back at its `return`
// The callee is called in a loop: in the straight-line form Silicon's own check ends in exit 3 beside the `permission` (measured)
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

struct pair {
  int k0;
  int k1;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1));

int holder(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == 1)
{
  int v = A.m0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_reads(p->k1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    keep(p);
    i = i + 1;
  }  // <- here
  return v;
}

int main(void)
{
  return 0;
}
