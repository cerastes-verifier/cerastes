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
struct P *gp;
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns(gp))
{
  (void)n;
  gp = &p[n];
}
