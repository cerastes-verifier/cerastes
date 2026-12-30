#include <cerastes.h>
struct S {
  int x;
  int y;
};

void not_below(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(p < q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(p < q));
  (void)p;
  (void)q;
}

void chosen(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && ((p < q) ? n == 1 : n == 2))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
}

void one_array(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(q < p));
  (void)p;
  (void)q;
}

void either(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p < q || n == 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
}

void callers(void)
{
  struct S s = {1, 2};
  int a[2] = {0, 0};
  int u = 0;
  int v = 0;
  one_array(&a[0], &a[1]);
  one_array(&a[0], &a[1]);
  one_array(&a[0], &a[1]);
  one_array(&a[0], &a[1]);
  one_array(&a[0], &a[1]);
  one_array(&a[0], &a[1]);
  one_array(&a[0], &a[1]);
  (void)a; (void)u; (void)v; (void)s.x;
}
