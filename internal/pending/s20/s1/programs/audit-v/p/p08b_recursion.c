#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
int rec(struct S *p, int d)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= d && d <= 2 && p->a[1] == 2)
    CERASTES_ENSURES(cerastes_owns(*p) && p->a[1] == 2)
    CERASTES_DECREASES(d)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{1, 2, 3}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s.a[1] == 2 && p->a[1] == 2) CERASTES_DECREASES(3 - i) while (i < 3) {
    s.n = i;
    if (d > 0) { rec(&s, d - 1); }
    p->n = i;
    i = i + 1;
  }
  CERASTES_CHECK(t.a[1] == 2);
  CERASTES_CHECK(t.n == 5);
  return s.n * 0 + t.n * 0;
}
int main(void) { struct S z = {{1, 2, 3}, 5}; return rec(&z, 2); }
