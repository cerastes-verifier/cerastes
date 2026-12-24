// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_returned_atom_other_type.c
// Pins: record 0076 item 8: `touch` carries the handed-out `n`'s atom, so the value of `n` is not known after its call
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
  CERASTES_CHECK(*q == 3);  // <- here
  return 0;
}
