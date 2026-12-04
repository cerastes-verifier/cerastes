// audit C-a item 2: an ordering as the guard of an atom
#include <cerastes.h>

void wr(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p < q ? cerastes_owns(*p) : 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && (p < q ? cerastes_owns(*p) : 1))
{
  (void)p; (void)q;
}

int caller_two_objects(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0};
  wr(a, b);   // guard false: nothing is passed
  return a[0] + b[0];
}

void wr2(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (!(p < q) ? cerastes_owns(*p) : 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && (!(p < q) ? cerastes_owns(*p) : 1))
{
  if (p == q) { *p = 5; }  // L21: p == q gives !(p < q)? only if p's offset not < itself: yes -> owns(*p): verifies
}
