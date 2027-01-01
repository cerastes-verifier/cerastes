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
  struct U a = {1, {{1, 2}, {3, 4}}};
  int r = get(&a.t[1].y); (void)r;
  return 0;
}
