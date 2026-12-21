#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  int c = K;
  (void)c;
  int v = get(p);
  return v;
}

int main(void)
{
  return 0;
}
