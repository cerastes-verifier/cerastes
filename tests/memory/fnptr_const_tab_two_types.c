// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R3 R7 advisor (b): two `const` tables of one signature, one of a contract type and one of the plain type, one function in both
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int plain_fn(int x);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

static low_fn *const t1[1] = {one};
static plain_fn *const t2[1] = {one};

int use(void)
    CERASTES_ENSURES(r, r >= 0)
{
  plain_fn *b = t2[0];
  low_fn *a = t1[0];
  int c = t1[0](0);
  CERASTES_CHECK(c >= 0);
  (void)c;
  int x = a(0);
  int y = b(0);
  return x + 0 * y;
}
