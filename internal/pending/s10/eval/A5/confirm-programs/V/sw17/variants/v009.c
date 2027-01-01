#include <cerastes.h>
#include <stddef.h>

struct T { int x; int y; };
struct U { int n; const struct T t[2]; };


void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  return *p == 9;
}

int main(void)
{
  const int a[2][1][2] = {{{1, 2}}, {{3, 4}}};
  put(((int *)&a[1][0][1]));
  return 0;
}
