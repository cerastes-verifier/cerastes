// audit C-a item 2: an ensures of a bodiless function that states an ordering of unrelated pointers: what a caller learns
#include <cerastes.h>

void claim(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && p < q);

int caller(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0};
  claim(a, b);
  CERASTES_CHECK(0 == 1);  // L11: does it verify? (trusted ensures contradicts two objects)
  return a[0] + b[0];
}
