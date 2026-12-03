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
struct H {
  struct P *q;
  int k;
};
void takes(struct H)
{
  (void)0;
}
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  struct H h = {&p[0], 0};
  takes(h);
}
struct H mk(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  struct H h = {&p[0], 0};
  return h;
}
