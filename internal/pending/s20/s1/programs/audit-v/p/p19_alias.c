#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a; struct P b; int k; };
int f(void)
{
  struct T s = {{1, 2}, {3, 4}, 5};
  struct T t = {{1, 2}, {3, 4}, 5};
  struct P *q = &s.b;
  struct T *z = &s;
  int *r = &t.k;
  int i = 0;
  LOOP3(i) { q->x = i; z->k = i; *r = i; i = i + 1; }
  CERASTES_CHECK(s.b.y == 4);
  CERASTES_CHECK(t.a.y == 2);
  return s.k * 0 + t.k * 0;
}
int g(void)
{
  struct P v[3] = {{1, 2}, {3, 4}, {5, 6}};
  struct P *q = &v[1];
  int i = 0;
  LOOP3(i) { q->x = i; q[1].x = i; (q - 1)->x = i; i = i + 1; }
  CERASTES_CHECK(v[1].y == 4);
  return v[0].x * 0;
}
int main(void) { return f() + g(); }
