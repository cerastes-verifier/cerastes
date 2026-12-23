// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two handed-out `static int` beside one output with a value fact of `*r`: where the result is `a`, the fact is about `a`
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 7);

int* make(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int a;
  static int b;
  if (k == 1)
  {
    return &a;
  }
  if (k == 2)
  {
    b = 0;
    int* q = get();
    if (q == &a)
    {
      CERASTES_CHECK(a == 7);
    }
  }
  return &b;
}
