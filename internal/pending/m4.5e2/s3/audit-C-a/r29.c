// audit C-a item 6: a read through q + 1 in a CHECK (reads like code: built by Part A): verifies; the twin line fails
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
int r29(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[2] == 7) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int *q = p + 1;
  CERASTES_CHECK(*(q + 1) == 7);
  CERASTES_CHECK(*(q - 1) == 7);   // L6 must fail (p[0] is unknown)
  return 0;
}
