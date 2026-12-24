// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 823): the handed-out local is a `bool` (a scalar), so it has one address: an output of exactly its type is listed (`Cover::Same`) and the local is accepted; the caller writes the result whether or not it is `s`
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
  CERASTES_CHECK(*p == false);
  return 0;
}
