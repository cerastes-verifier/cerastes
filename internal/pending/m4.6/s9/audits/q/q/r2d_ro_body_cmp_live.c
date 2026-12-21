#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(const int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && cerastes_live(p))
{
  if (p == &K[i]) {
    return get(p);
  }
  return 0;
}

int main(void)
{
  return 0;
}
