#include <cerastes.h>
#include <stddef.h>

struct T { int x; int y; };
struct U { int n; const struct T t[2]; };


void put(long *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

int get(const long *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  return *p == 9;
}

int main(void)
{
  const long a[2] = {1, 2};
  put(((long *)&a[1]));
  return 0;
}
