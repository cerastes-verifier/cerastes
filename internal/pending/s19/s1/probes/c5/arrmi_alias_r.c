#include <cerastes.h>
#include <stddef.h>
static const int A[2] = {1, 2};
struct s { int a[2]; int c; };
void getm(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)p;
}
int f(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const int *q = A;
  if (&p->c == q) {
    getm(p);
  }
  return 0;
}
int main(void)
{
  return 0;
}
