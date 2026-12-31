#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct H { int *p; int k; };
void set(struct H *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
    CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p))
{ *h->p = 9; h->k = 1; }
int f(void)
{
  struct P s = {1, 2};
  struct P t = {3, 4};
  struct H h;
  h.p = &s.x;
  h.k = 0;
  int i = 0;
  LOOP3(i) { set(&h); i = i + 1; }
  CERASTES_CHECK(t.y == 4);
  return s.x * 0 + s.y * 0 + h.k * 0;
}
int main(void) { return f(); }
