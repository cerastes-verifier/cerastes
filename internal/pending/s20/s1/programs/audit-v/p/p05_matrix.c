#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct M { int n; int m[2][2]; };
struct M2 { int m[2][2]; int n; };
int f(void)
{
  struct M s = {0, {{1, 2}, {3, 4}}};
  int i = 0;
  LOOP3(i) { s.n = i; i = i + 1; }
  CERASTES_CHECK(s.m[1][0] == 3);
  return s.n * 0;
}
int g(void)
{
  struct M2 s = {{{1, 2}, {3, 4}}, 0};
  int i = 0;
  LOOP3(i) { s.n = i; i = i + 1; }
  CERASTES_CHECK(s.m[1][0] == 3);
  return s.n * 0;
}
int h(void)
{
  int m[2][2] = {{1, 2}, {3, 4}};
  struct M t = {0, {{5, 6}, {7, 8}}};
  int i = 0;
  LOOP3(i) { t.n = i; t.m[0][0] = i; i = i + 1; }
  CERASTES_CHECK(m[1][0] == 3);
  return t.n * 0;
}
int k(void)
{
  struct M s = {0, {{1, 2}, {3, 4}}};
  struct M t = {9, {{5, 6}, {7, 8}}};
  struct M2 u = {{{5, 6}, {7, 8}}, 9};
  int i = 0;
  LOOP3(i) { t.m[1][1] = i; u.m[0][1] = i; i = i + 1; }
  CERASTES_CHECK(s.m[1][0] == 3 && s.n == 0);
  CERASTES_CHECK(t.n == 9);
  CERASTES_CHECK(u.n == 9);
  return t.n * 0;
}
int main(void) { return f() + g() + h() + k(); }
