#include "j.h"
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int s2(void)
{
  static int cnt;
  cnt = 3;
  int *g = get();
  *g = 5;
  CERASTES_CHECK(cnt == 3);
  return 0;
}
int main(void)
{
  return s2();
}
