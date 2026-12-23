// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_static_caller.c
// Pins: the `static` local's value is not kept across the call, whatever the contract grants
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
  CERASTES_CHECK(last == before);  // <- here
  return before > last ? before : last;
}
