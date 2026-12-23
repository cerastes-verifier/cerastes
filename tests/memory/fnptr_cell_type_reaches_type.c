// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a function type whose parameter leads to the type of `f` gives no recursion where nothing calls through it: the pointer is taken from another unit and not called
#include <cerastes.h>
#include <stddef.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

typedef void k1_fn(struct ops *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o));

// Another unit defines it. What it returns may call the callback of the structure that it is handed.
k1_fn *get_runner(void)
    CERASTES_ENSURES(r, r != NULL);

static int f(int x)
{
  struct ops o = {f};
  k1_fn *run = get_runner();
  if (run == NULL || o.cb == NULL) {
    return 1;
  }
  CERASTES_CHECK(o.cb == f);
  return x * 0;
}

int use(int x)
{
  return f(x);
}
