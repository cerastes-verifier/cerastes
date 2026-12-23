// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_foreign_op_other.c
// Pins: record 0076 item 8: advisor report 1 Q1 (i): `cb` is registered as a hook and calls an operation from outside, of another type, which may call the hook
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

void set_hook(void (*h)(void))
    CERASTES_ENSURES(true);

unop get_op(void)
    CERASTES_ENSURES(true);

static void cb(void)
{
  static int n = 0;
  unop p = get_op();
  n = 1;
  if (p != NULL)
  {
    p(0);
  }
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
