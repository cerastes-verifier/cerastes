// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: a plain function type gives nothing: a pointer parameter to a structure that holds a callback is no road to it, also when the structure is completed after the type
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);
struct ops;
typedef void k1_fn(struct ops *o);

k1_fn *get_runner(void)
    CERASTES_ENSURES(r, r != NULL);

struct ops {
  plain_fn *cb;
};

static int f(int x)
{
  struct ops o = {f};
  k1_fn *run = get_runner();
  run(&o);
  return x;
}

int use(int x)
{
  return f(x);
}
