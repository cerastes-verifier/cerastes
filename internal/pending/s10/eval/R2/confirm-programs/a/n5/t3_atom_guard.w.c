#include <cerastes.h>
#include <stddef.h>
int cnd(int *p, int k, int *i)
    CERASTES_REQUIRES((k == 0 ? cerastes_owns(*p) : cerastes_reads(*p)) && cerastes_owns(*i) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, (k == 0 ? cerastes_owns(*p) : cerastes_reads(*p)) && cerastes_owns(*i) && *i == 1 && r == 1 && (k != 0 || *p == cerastes_old(*p) + 1) && (k == 0 || *p == cerastes_old(*p)))
{
  if (k == 0) {
    *p = *p + 1;
  }
  *i = 1;
  return 1;
}
int main(void)
{
  int a = 0;
  int x = 0;
  int y = 0;
  int *p = &y;
  int v = 10 * (a == 0 ? cnd(p, x, &x) : 0) + y;
  CERASTES_CHECK(v == 10);
  return v - 10;
}
