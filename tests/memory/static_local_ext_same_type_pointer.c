// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 823): the handed-out local is a pointer (a scalar), so it has one address: an output of exactly its type is listed (`Cover::Same`) and the local is accepted; the caller writes the result whether or not it is `s`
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
  CERASTES_CHECK(*p == NULL);
  return 0;
}
