// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 refuses a HANDED-OUT local only: a counter that nobody hands out beside a declared-only function with an output of another type (`long`) is accepted, and the result keeps its value across a call that changes the counter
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
  CERASTES_CHECK(*p == 1);
  return k < 0;
}
