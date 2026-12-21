#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(const int *p)
    CERASTES_REQUIRES(p == K)
{
  return get(p);
}

int main(void)
{
  return 0;
}
