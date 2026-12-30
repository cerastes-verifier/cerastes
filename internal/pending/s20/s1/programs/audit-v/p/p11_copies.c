#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct W { struct S in; struct S out; int k; };
int f(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{4, 5, 6}, 7};
  struct S u = {{7, 8, 9}, 1};
  struct W w = {{{1, 2, 3}, 5}, {{1, 2, 3}, 5}, 8};
  int i = 0;
  LOOP3(i) { s = t; w.in = t; i = i + 1; }
  CERASTES_CHECK(u.a[1] == 8 && u.n == 1);
  CERASTES_CHECK(t.a[1] == 5 && t.n == 7);
  CERASTES_CHECK(w.out.a[1] == 2 && w.out.n == 5 && w.k == 8);
  return s.n * 0;
}
int g(void)
{
  int d[3] = {4, 5, 6};
  struct S s = {{1, 2, 3}, 5};
  int i = 0;
  LOOP3(i) {
    int z[3] = {0};
    struct S v = {{0}, 0};
    struct S c = s;
    z[1] = i;
    v.a[1] = i + c.n * 0;
    i = i + z[1] * 0 + v.a[1] * 0 + 1;
  }
  CERASTES_CHECK(d[1] == 5);
  CERASTES_CHECK(s.a[1] == 2 && s.n == 5);
  return 0;
}
void hp(struct S *p, struct S *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
  struct S u = {{7, 8, 9}, 1};
  int i = 0;
  LOOP3(i) { *p = *q; i = i + 1; }
  CERASTES_CHECK(u.a[1] == 8 && u.n == 1);
}
int main(void) { return f() + g(); }
