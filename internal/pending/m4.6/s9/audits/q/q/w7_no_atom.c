#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(const int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && p != NULL)
{
  int c = K[i];
  return c + get(p) - get(p);
}

int main(void)
{
  return 0;
}
