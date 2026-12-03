#include <cerastes.h>
#include <stdlib.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
void f(void)
{
  struct P *h = malloc(sizeof(struct P));
  if (h == NULL) {
    return;
  }
  sink(h);
  free(h);
}
void g(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  free(&p[n]);
}
