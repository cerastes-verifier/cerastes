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
void f(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  sink(p + i);
  sink(&p[i]);
  struct P *q = p + n;
  sink(q - 1);
  sink(q - (n - i));
  struct P *w = p;
  w += i;
  sink(w);
}
