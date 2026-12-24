// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_bool.c
// Pins: record 0076 items 8 and 19: the result of `get` may be `s` (a `bool` (a scalar)), so the value written through `q` is not known after the write through `p`
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

bool* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

bool* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static bool s;
  return &s;
}

int use(void)
{
  bool* p = get();
  bool* q = where();
  *q = true;
  *p = false;
  CERASTES_CHECK(*q == true);  // <- here
  return 0;
}
