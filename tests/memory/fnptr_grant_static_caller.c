// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: a caller that no longer counts among those a declared-only function may call back, beside `static` locals: its own `static` and another function's are still held and passed
// Pre-registered from briefings/grants.md (G1 to G5) before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>

typedef void fn_t(void);

struct box {
  fn_t *cb;
};

void ext(const struct box *t) CERASTES_ENSURES(true);

int counter(void)
{
  static int n;
  if (n < 1000) {
    n = n + 1;
  }
  return n;
}

static void leaf(void)
{
}

int caller(void)
{
  static int last;
  struct box b = {leaf};
  int before = counter();
  last = before;
  ext(&b);
  return before > last ? before : last;
}
