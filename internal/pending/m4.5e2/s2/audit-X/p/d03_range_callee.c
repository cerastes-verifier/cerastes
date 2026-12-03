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
void one(struct P *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 1)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)q;
  (void)m;
}
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  one(&p[n], 1);
}
