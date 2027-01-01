#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE int val(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int x = 1;
  CERASTES_CHECK(val(&x) == 1);
  x = 5;
  CERASTES_CHECK(val(&x) == 1);
  return x;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
