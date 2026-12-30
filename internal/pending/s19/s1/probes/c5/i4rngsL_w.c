#include <cerastes.h>
#include <stddef.h>
void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}
void get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)p;
}
void keepr_range(const int *p, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_reads_range(p, n))
{
  (void)p;
}
void get_range(const int *p, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)p;
}
const int *same(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*r) && r == p)
{
  return p;
}

void keepl(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}
void getl(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
  (void)p;
}
static const int K = 1;
int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  (void)"abc"[0];
  const int *q = same(p);
  const int *kp = &K;
  if (p == kp) {
    keepr_range(q, 1);
  }
  return 0;
}
int main(void)
{
  return 0;
}
