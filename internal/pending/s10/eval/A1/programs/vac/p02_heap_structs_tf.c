// H30 vacuity probe (gen.py): tf
#include <cerastes.h>
#include <stdlib.h>
struct P { int x; int y; };
int f(struct P *v, size_t n)
    CERASTES_REQUIRES(n >= 1 && n <= 4 && cerastes_owns_range(v, n))
    CERASTES_ENSURES(r, cerastes_owns_range(v, n) && 0 <= r && r <= 9)
{
  CERASTES_CHECK(1 == 1);
  v[n - 1].y = 1;
  struct P *e = v + n;
  int d = (int)(e - v);
  int lt = (&v[0].x < &v[0].y);
  return d + lt;
}
int main(void)
{
  size_t n = 2;
  struct P *v = (struct P *)malloc(n * sizeof(struct P));
  if (v == NULL) {
    return 0;
  }
  v[0].x = 0;
  v[0].y = 0;
  v[1].x = 0;
  v[1].y = 0;
  int r = f(v, n);
  CERASTES_CHECK(1 == 0);
  free(v);
  return r > 100;
}
