// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19: an atom that a function without a body takes and gives back (`touch`'s `owns(*p)` of a `long`) is no output, so the handed-out `int` local beside it is accepted
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

void touch(long* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n = 0;
  return &n;
}

int use(void)
{
  int* q = where();
  *q = 3;
  CERASTES_CHECK(*q == 3);
  long v = 1;
  touch(&v);
  *q = 4;
  CERASTES_CHECK(*q == 4);
  return 0;
}
