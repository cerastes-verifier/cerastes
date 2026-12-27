// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a holder of a `const` structure lends its own `reads(p->m1)` parameter to a callee that does not hold the block
// From il-analyst-l-c's probe v03 (Audit G, should-fix 1: exit 3 before the split at the lend)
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

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == 1)
{
  int v = A.m0;
  int w = get(p);
  CERASTES_CHECK(w == p->m1);
  return w == p->m1 ? v : 0;
}

int main(void)
{
  const struct triple lo = {1, 2, 3};
  int r = holder(&lo);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
