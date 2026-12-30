// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_live_keeper.c
// Pins: the twin: the holder also lends the callee the liveness of `A` itself, which it holds as a fixed share and must give back: `permission` at the `return`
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
  const struct triple *k = &A;
  int v = A.m0;
  watch(p);
  watch(k);
  return v;  // <- here
}

int main(void)
{
  return 0;
}
