#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(const int *p, const int *q)
{
  return p == q;
}
void f(void)
{
  int *p = NULL;
  int *q = NULL;
  {
    int y = 1;
    p = &y;
    q = p;
  }
  CERASTES_CHECK(same(p, q));
}
