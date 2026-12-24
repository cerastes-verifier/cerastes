#include <cerastes.h>
#include <stddef.h>
int *where(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns(*p))
    CERASTES_ENSURES(r, r != NULL && (p == NULL || cerastes_owns(*p)))
{
  static int s;
  if (p != NULL) {
    s = 3;
    *p = 5;
    CERASTES_CHECK(s == 3);
  }
  return &s;
}
