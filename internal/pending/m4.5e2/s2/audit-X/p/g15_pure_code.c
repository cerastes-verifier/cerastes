#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
CERASTES_PURE int getx(const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
{
  return q->x;
}
int f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  return getx(&p[n]);
}
