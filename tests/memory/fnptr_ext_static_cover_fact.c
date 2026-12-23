// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a handed-out `static` structure with two leaves beside a handed-out `static int`, on a declared-only function with a value fact of `*r`: where the result is the cell, the fact is about that cell
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct two
{
  int a;
  int b;
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 7);

int* make(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  static int g;
  if (k == 1)
  {
    return &s.a;
  }
  if (k == 2)
  {
    s.b = 0;
    int* q = get();
    if (q == &g)
    {
      CERASTES_CHECK(g == 7);
    }
  }
  return &g;
}
