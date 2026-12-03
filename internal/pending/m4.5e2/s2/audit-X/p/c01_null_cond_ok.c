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
void f(struct P *p, int n, int c)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sink(NULL);
  sink(c ? p : NULL);
  sink(c ? &p[0] : p);
  sink(((void)0, p));
}
