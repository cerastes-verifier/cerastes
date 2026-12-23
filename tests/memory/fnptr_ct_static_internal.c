// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 with a contract type: the owner of the `static` local is internal and not converted, so no call through a pointer can reach it: its value is known after the call
#include <cerastes.h>
#include <stddef.h>

typedef void hook_fn(void)
    CERASTES_ENSURES(true);

static void noop(void)
{
}

static int count_up(hook_fn *h)
    CERASTES_REQUIRES(h != NULL)
{
  static int n = 0;
  n = 1;
  h();
  CERASTES_CHECK(n == 1);
  return n;
}

int main(void)
{
  return count_up(noop);
}
