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
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  CERASTES_CHECK(getx(p) == p->x);
}
