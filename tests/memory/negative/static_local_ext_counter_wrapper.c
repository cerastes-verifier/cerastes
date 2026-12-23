// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/static_local_ext_counter.c
// Pins: record 0076 item 8, the "One helper" bullet: a function with a body that returns a declared-only function's `int*` carries the counter's atom, so by type it hands the counter out (conservative): the result may be the counter, which `count` changes
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int count(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

int* wrap(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  return get();
}

int use(void)
{
  int* p = get();
  *p = 1;
  (void)count();
  CERASTES_CHECK(*p == 1);  // <- here
  return 0;
}
