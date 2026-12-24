// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_pointer.c
// Pins: record 0076 items 8 and 19: the result of `get` may be `s` (a pointer (a scalar)), so the value written through `q` is not known after the write through `p`
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int g;

int** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int* s;
  return &s;
}

int use(void)
{
  int** p = get();
  int** q = where();
  *q = &g;
  *p = NULL;
  CERASTES_CHECK(*q == &g);  // <- here
  return 0;
}
