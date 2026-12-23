// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: a contract without an atom grants nothing: a structure pointer is no road to its callback (and the caller keeps what it knows of the cell)
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

void run(struct ops *p) CERASTES_ENSURES(true);

static int f(int x)
{
  struct ops o = {f};
  run(&o);
  CERASTES_CHECK(o.cb != NULL);
  return x;
}

int use(int x)
{
  return f(x);
}
