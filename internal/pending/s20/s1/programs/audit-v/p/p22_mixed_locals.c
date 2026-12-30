#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
void z(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{ a[0] = 9; }
int f(void)
{
  int x = 4;
  int *px = &x;
  struct S s = {{1, 2, 3}, 5};
  int v[3] = {1, 2, 3};
  int m[2][2] = {{1, 2}, {3, 4}};
  struct P w[2] = {{1, 2}, {3, 4}};
  int i = 0;
  LOOP3(i) { s.n = i; s.a[1] = i; w[1].x = i; z(s.a); i = i + 1; }
  CERASTES_CHECK(x == 4);
  CERASTES_CHECK(v[1] == 2);
  CERASTES_CHECK(m[1][0] == 3);
  CERASTES_CHECK(w[0].y == 2 && w[1].y == 4);
  return *px * 0;
}
int g(void)
{
  int x = 4;
  int *px = &x;
  struct S s = {{1, 2, 3}, 5};
  int v[3] = {1, 2, 3};
  int i = 0;
  LOOP3(i) { z(v); *px = i; i = i + 1; }
  CERASTES_CHECK(s.a[1] * 0 == 0);
  return 0;
}
int main(void) { return 0; }
