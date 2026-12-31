#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct R { struct P v[2]; int m[2][2]; int n; };
int f(void)
{
  struct R s = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}, 9};
  int i = 0;
  LOOP3(i) { s.v[1].x = i; i = i + 1; }
  CERASTES_CHECK(s.m[1][0] == 7);
  CERASTES_CHECK(s.v[1].y == 4);
  CERASTES_CHECK(s.n == 9);
  return 0;
}
int g(void)
{
  struct R s = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}, 9};
  int i = 0;
  LOOP3(i) { s.m[1][0] = i; i = i + 1; }
  CERASTES_CHECK(s.v[1].x == 3);
  CERASTES_CHECK(s.n == 9);
  return 0;
}
void h(struct R *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->m[1][0] == 7 && p->v[1].x == 3 && p->n == 9)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  LOOP3(i) { p->v[0].y = i; i = i + 1; }
  CERASTES_CHECK(p->v[1].x == 3);
}
void k(struct R *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->m[1][0] == 7 && p->v[1].x == 3 && p->n == 9)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  LOOP3(i) { p->m[0][0] = i; i = i + 1; }
  CERASTES_CHECK(p->m[0][1] * 0 == 0);
}
int main(void) { return 0; }
