#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct S g;
struct S g2;
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 5)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  if (p == &g) {
    int i = 0;
    LOOP3(i) { g.n = i; i = i + 1; }
    CERASTES_CHECK(p->a[1] == 5);
  }
}
void f2(int *r)
    CERASTES_REQUIRES(cerastes_owns(*r) && cerastes_owns(g.a) && g.a[1] == 5)
    CERASTES_ENSURES(cerastes_owns(*r) && cerastes_owns(g.a))
{
  if (r == &g.n) {
    int i = 0;
    LOOP3(i) { g.n = i; i = i + 1; }
    CERASTES_CHECK(g.a[1] == 5);
  }
}
void f3(int *r)
    CERASTES_REQUIRES(cerastes_owns_range(r, 3) && cerastes_owns(g2.a) && g2.a[1] == 5 && cerastes_owns(g.n))
    CERASTES_ENSURES(cerastes_owns_range(r, 3) && cerastes_owns(g2.a) && cerastes_owns(g.n))
{
  if (r == g.a) {
    int i = 0;
    LOOP3(i) { g.a[1] = i; g.n = i; i = i + 1; }
    CERASTES_CHECK(g2.a[1] == 5);
  }
}
void f4(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(g.a) && g.a[1] == 5 && p->a[2] == 6)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(g.a))
{
  if (p == &g2) {
    int i = 0;
    LOOP3(i) { g2.n = i; g2.a[0] = i; i = i + 1; }
    CERASTES_CHECK(g.a[1] == 5);
  }
}
void f5(struct S *p, int *r)
    CERASTES_REQUIRES(cerastes_owns(p->n) && cerastes_owns(*r) && cerastes_owns(g.a) && g.a[1] == 5)
    CERASTES_ENSURES(cerastes_owns(p->n) && cerastes_owns(*r) && cerastes_owns(g.a))
{
  if (p == &g && r == &g2.n) {
    int i = 0;
    LOOP3(i) { g.n = i; g2.n = i; i = i + 1; }
    CERASTES_CHECK(g.a[1] == 5);
  }
}
int main(void) { return 0; }
