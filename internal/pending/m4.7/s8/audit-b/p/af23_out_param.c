#include <cerastes.h>
#include <stddef.h>
void fetch(int** out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && *out != NULL && cerastes_owns(**out));
void keep(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  static int s;
  keep(&s);
  int* g = NULL;
  fetch(&g);
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
}
