// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_counter_other_type.c
// Pins: record 0076 items 8 and 19: a wrong value of the `long` the declared-only function hands over is reported, so the accepted program above is not vacuous
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

long* get(void)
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

int use(void)
{
  long* p = get();
  *p = 1;
  int k = count();
  CERASTES_CHECK(*p == 2);  // <- here
  return k < 0;
}
