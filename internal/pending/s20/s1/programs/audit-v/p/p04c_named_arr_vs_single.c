#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a[2]; struct P b; int k; };
int f(void)
{
  struct T s = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  int i = 0;
  LOOP3(i) { s.b.x = i; i = i + 1; }
  CERASTES_CHECK(s.a[1].x == 7);
  CERASTES_CHECK(s.k == 9);
  return s.b.x * 0;
}
int g(void)
{
  struct T s = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  int i = 0;
  LOOP3(i) { s.a[1].y = i; i = i + 1; }
  CERASTES_CHECK(s.a[1].x == 7);
  CERASTES_CHECK(s.b.y == 6);
  CERASTES_CHECK(s.k == 9);
  return s.b.x * 0;
}
int main(void) { return f() + g(); }
