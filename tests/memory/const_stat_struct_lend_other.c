// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a holder of a `const` structure (the parameter's structure type is another one) lends its own `reads(p->k1)` parameter to a callee that does not hold the block
// From il-analyst-l-c's probe v07 (Audit G, should-fix 1)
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

static int get(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == p->k1)
{
  return p->k1;
}

int holder(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == 1)
{
  int v = A.m0;
  int w = get(p);
  CERASTES_CHECK(w == p->k1);
  return w == p->k1 ? v : 0;
}

int main(void)
{
  const struct pair lo = {1, 2};
  int r = holder(&lo);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
