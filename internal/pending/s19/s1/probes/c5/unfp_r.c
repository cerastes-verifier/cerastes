#include <cerastes.h>
#include <stddef.h>
CERASTES_PREDICATE bool P(int *p)
{
  return cerastes_owns_block(p);
}
void get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)p;
}
int f(int *p, const int *q)
    CERASTES_REQUIRES(P(p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, P(p) && cerastes_reads(*q))
{
  (void)"abc"[0];
  CERASTES_UNFOLD(P(p));
  get(q);
  CERASTES_FOLD(P(p));
  return 0;
}
int main(void)
{
  return 0;
}
