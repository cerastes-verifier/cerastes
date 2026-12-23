// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: implementers converted only by static initializers (a global, a structure leaf, a `static` local) that meet their types; nothing calls them
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1);

static int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

typedef int nonneg_fn(void)
    CERASTES_ENSURES(r, r >= 0);

static int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

struct pair {
  step_fn *s;
  nonneg_fn *n;
};

static step_fn *gs = step;
static struct pair gp = {step, one};

int use(void)
{
  static nonneg_fn *sn = one;
  return sn != NULL;
}

int main(void)
{
  CERASTES_CHECK(gs == step && gp.n == one);
  return (use() != 0) + (gs != NULL) + (gp.n != NULL);
}
