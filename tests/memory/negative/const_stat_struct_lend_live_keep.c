// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_live.c
// Pins: a callee keeps the liveness share of the parameter: the holder cannot give its `reads` back at its `return`
// The holder promises nothing about the member: with an `ensures` Silicon's own check ends in exit 3 (measured)
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

// Another unit defines it: it keeps the liveness share it is given.
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
{
  int v = A.m0;
  watch(p);
  return v;  // <- here
}

int main(void)
{
  return 0;
}
