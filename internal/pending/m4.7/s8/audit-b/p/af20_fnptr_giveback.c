#include <cerastes.h>
#include <stddef.h>
typedef int* getter_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(getter_fn* get)
    CERASTES_REQUIRES(get != NULL)
{
  static int s;
  keep(&s);
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
}
