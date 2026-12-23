// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same through a contract type (`fnptr_ext_<k>` carries the handed-out locals): the fact of `*r` is about the cell the result is
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct two
{
  int a;
  int b;
};

typedef int* get_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 7);

int* make(int k, get_fn* get)
    CERASTES_REQUIRES(get != NULL)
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
