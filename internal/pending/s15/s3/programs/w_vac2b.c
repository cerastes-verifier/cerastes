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
int v2(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(p->x))
    CERASTES_ENSURES(r, cerastes_owns(p->x))
{
  const struct P L[2] = {{1, 2}, {3, 4}};
  const struct S ls = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}, 9};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    const int lm[2][2] = {{i, 1}, {2, 3}};
    const struct E le[1] = {{{i, 2}, 3}};
    p->x = L[i].x;
    p->x = lm[i][0];
    p->x = le[0].a[0];
    p->x = ls.m[i][0];
    p->x = ls.v[i].x;
    p->x = get(&L[i].y);
    p->x = get(&lm[1][i]);
    p->x = get(&ls.m[i][1]);
    p->x = get(&T[i].x);
    p->x = get(&M[1][i]);
    i = i + 1;
  }
  CERASTES_CHECK(0 == 1);  // MUSTFAIL
  return 0;
}
int main(void) { return 0; }
