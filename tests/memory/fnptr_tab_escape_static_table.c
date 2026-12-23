// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8: the owner of a `static` local is in no table: a mutable static table
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void (*hook)(void);

void fire(void)
    CERASTES_ENSURES(true);

static void cb(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1);
  if (n > 1)
  {
    n = 0;
  }
}

static void other(void)
{
}

static hook hooks[1] = {other};

int main(void)
{
  hooks[0]();
  cb();
  return 0;
}
