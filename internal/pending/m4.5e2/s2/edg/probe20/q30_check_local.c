#include <cerastes.h>

void f(void) {
  int a[3] = {1, 2, 3};
  int *q = &a[0];
  CERASTES_CHECK(q + 1 == &a[1]);
  CERASTES_CHECK(q + 2 - q == 2);
  (void)q;
}
