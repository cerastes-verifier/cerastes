// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8: the same without a grant of the table (a table inside a granted object): no cycle
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

struct tab
{
  unop_fn *f[2];
};

void fire(const struct tab *s)
    CERASTES_REQUIRES(cerastes_live(s))
    CERASTES_ENSURES(cerastes_live(s));

static int handler(int x)
{
  struct tab o = {{NULL, NULL}};
  fire(&o);
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};
  return h[0] != NULL;
}
