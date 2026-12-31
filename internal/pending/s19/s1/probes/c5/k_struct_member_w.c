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

static const int A[2] = {1, 2};
struct s { int x; };
int f(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(p->x))
    CERASTES_ENSURES(r, cerastes_reads(p->x))
{
  const int *kp = A;
  if (&p->x == kp) {
    keepr(&p->x);
  }
  return 0;
}
int main(void)
{
  return 0;
}
