// expect: error null-dereference @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_plain_type.c
// Pins: G1: the program is verified, not skipped: the runner may be null
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);
struct ops;
typedef void k1_fn(struct ops *o);

k1_fn *get_runner(void)
    CERASTES_ENSURES(true);

struct ops {
  plain_fn *cb;
};

static int f(int x)
{
  struct ops o = {f};
  k1_fn *run = get_runner();
  run(&o);  // <- here
  return x;
}

int use(int x)
{
  return f(x);
}
