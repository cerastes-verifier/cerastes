// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a member of a nested structure member
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
};

struct device {
  struct ops ops;
  int id;
};

int fire(struct device *d, int x)
    CERASTES_REQUIRES(cerastes_owns(*d) && d->ops.cb != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*d))
{
  return d->ops.cb(x);
}

int use(int x)
{
  struct device d = {{inc}, 3};
  return fire(&d, x) > 0 && d.id == 3;
}
