// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the owner is not registered (another function is) and is reached only from `main`: a later declared-only function takes nothing of it
#include <cerastes.h>

void set_hook(void (*h)(void))
    CERASTES_ENSURES(true);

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

int main(void)
{
  set_hook(other);
  cb();
  return 0;
}
