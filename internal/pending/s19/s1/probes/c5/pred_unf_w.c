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

CERASTES_PREDICATE bool P(const int *p)
{
  return cerastes_reads(*p);
}
static const int K = 1;
int f(const int *p, const int *q)
    CERASTES_REQUIRES(P(p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, P(p) && cerastes_reads(*q))
{
  CERASTES_UNFOLD(P(p));
  if (p == q) {
    keepr(q);
  }
  CERASTES_FOLD(P(p));
  return 0;
}
int main(void)
{
  return 0;
}
