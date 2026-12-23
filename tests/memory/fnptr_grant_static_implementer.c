// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: the same where the `static` local is in the implementer and the call is in a loop
// Pre-registered from briefings/grants.md (G1 to G5) before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>

typedef void fn_t(void);

struct box {
  fn_t *cb;
};

void ext(const struct box *t) CERASTES_ENSURES(true);

void tick(void) CERASTES_ENSURES(true);

static void leaf(void)
{
  static int hits;
  hits = 1;
  tick();
  if (hits < 1000) {
    hits = hits + 1;
  }
}

int caller(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  struct box b = {leaf};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    ext(&b);
    i++;
  }
  return i;
}
