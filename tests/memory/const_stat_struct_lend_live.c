// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a holder of a `const` structure lends the liveness of its own parameter to a `cerastes_live` callee
// From il-analyst-l-c's probe f09 (exit 3 before)
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

static int touch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 0)
{
  return p == NULL;
}

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == 1)
{
  int v = A.m0;
  int w = touch(p);
  CERASTES_CHECK(w == 0);
  return w == 0 ? v : 0;
}

int main(void)
{
  const struct triple lo = {1, 2, 3};
  int r = holder(&lo);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
