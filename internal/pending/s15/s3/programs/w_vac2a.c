#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct E { int a[2]; int k; };
struct S { struct P v[2]; int m[2][2]; int z; };
static const struct P T[3] = {{1, 2}, {3, 4}, {5, 6}};
static const struct P T2[3] = {{1, 2}, {3, 4}, {5, 6}};
static const int M[2][3] = {{1, 2, 3}, {4, 5, 6}};
static const int M2[2][3] = {{1, 2, 3}, {4, 5, 6}};
static const struct E EE[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
static const struct S s = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}, 9};
static struct P MT[3] = {{1, 2}, {3, 4}, {5, 6}};
static int MM[2][3] = {{1, 2, 3}, {4, 5, 6}};
static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int v1(struct P *p, int *r, int *a)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(p->y) && cerastes_owns(*r) && cerastes_owns_range(a, 3))
    CERASTES_ENSURES(res, cerastes_owns(p->x) && cerastes_owns(p->y) && cerastes_owns(*r) && cerastes_owns_range(a, 3))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    p->x = T[i].x;
    p->y = M[i][i];
    *r = EE[i].a[i];
    a[i] = s.v[i].y;
    a[2] = s.m[i][i];
    MT[i].x = T[i].y;
    MM[i][0] = M[i][2];
    i = i + 1;
  }
  CERASTES_CHECK(0 == 1);  // MUSTFAIL
  return 0;
}
int main(void) { return 0; }
