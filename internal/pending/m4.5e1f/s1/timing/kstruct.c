#include "h.h"
static const struct B K = {{1, 2, 3, 4}, 5};
int f(void)
{
  keep_slot(&K.a[1]);
  struct B t = K;
  return t.a[3];
}
