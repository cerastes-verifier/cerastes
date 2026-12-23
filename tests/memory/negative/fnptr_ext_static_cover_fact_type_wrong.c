// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_cover_fact_type.c
// Pins: through a contract type the fact of `*r` says nothing about the structure's last leaf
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
      CERASTES_CHECK(s.b == 7);  // <- here
    }
  }
  return &g;
}
