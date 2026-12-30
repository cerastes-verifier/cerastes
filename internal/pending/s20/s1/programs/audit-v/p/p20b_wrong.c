#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a[2]; struct P b; int k; };
struct S g;
struct S g2;
void wl(int *r)
    CERASTES_REQUIRES(cerastes_owns(*r) && *r == 5)
    CERASTES_ENSURES(cerastes_owns(*r))
{
  if (r == &g2.n) {
    int i = 0;
    LOOP3(i) { g2.n = 9; i = i + 1; }
    CERASTES_CHECK(*r == 5); /* wrong: line 15 */
  }
}
void wm(int *r)
    CERASTES_REQUIRES(cerastes_owns(*r) && *r == 5)
    CERASTES_ENSURES(cerastes_owns(*r))
{
  if (r == &g2.n) {
    int i = 0;
    LOOP3(i) { *r = 9; i = i + 1; }
    CERASTES_CHECK(g2.n == 5); /* wrong: line 25 */
  }
}
int wn(void)
{
  struct T s = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  struct T t = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  struct T *z = &t;
  int i = 0;
  LOOP3(i) { z->b.y = 9; s.k = i; i = i + 1; }
  CERASTES_CHECK(t.b.y == 6); /* wrong: line 35 */
  return 0;
}
void wo(struct S *p, struct S *q)
    CERASTES_REQUIRES(cerastes_owns(g.a) && cerastes_owns(*p) && g.a[1] == 5)
    CERASTES_ENSURES(cerastes_owns(g.a) && cerastes_owns(*p))
{
  if (q == &g) {
    int i = 0;
    LOOP3(i) { q->a[1] = 9; p->n = i; i = i + 1; }
    CERASTES_CHECK(g.a[1] == 5); /* wrong: line 46 */
  }
}
int main(void) { return 0; }
