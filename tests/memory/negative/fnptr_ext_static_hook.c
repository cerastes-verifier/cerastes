// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_hook_other.c
// Pins: record 0076 item 8: the owner is registered as a hook (`set_hook(cb); ... fire();`), so a declared-only function may call it: converted, hence escaped, though `static`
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
  CERASTES_CHECK(n == 1);  // <- here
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
  set_hook(cb);
  other();
  return 0;
}
