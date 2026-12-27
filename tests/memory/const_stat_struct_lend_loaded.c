// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a holder of a `const` structure lends the liveness of a pointer that it loads from a parameter's cell
// From il-analyst-l-c's probe f31 (exit 3 before)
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

void holder(const struct triple *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_live(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp) && cerastes_live(*pp))
{
  int v = A.m0;
  int w = touch(*pp);
  CERASTES_CHECK(w == 0);
  if (w != 0 || v != 1) {
    return;
  }
}

int main(void)
{
  const struct triple a = {1, 2, 3};
  const struct triple *q = &a;
  holder(&q);
  return 0;
}
