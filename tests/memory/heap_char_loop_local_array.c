// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (f) and 0065 item 19 (il-analyst-h section 5, point (3)): a loop over a pointer into a LOCAL `char` array (`q = a`, stepped `q++`) in a unit that holds a counted `char` block: the loop place is taken only where the function holds the block's token, so the walk over the local array verifies beside `heap_part`'s counted block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: (a) a stepped copy of a local array's pointer as heap_array_walk_pointer.c's (the tutorial's arrays_walk.c is the array-only form), (b) no false alarm from the unit-wide array-allocated `char` (a false alarm would be fail closed: then this becomes a pin, M8)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zero_at(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

int heap_part(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 4;
  int w = p[0];
  free(p);
  return w;
}

int walk_local(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = {1, 1, 1, 1};
  char *q = a;
  int i = 0;
  CERASTES_INVARIANT(q == a + i && 0 <= i && i <= 4 && cerastes_forall(zero_at, a, i))
  CERASTES_DECREASES(4 - i)
  for (; i < 4; i++, q++) {
    *q = 0;
  }
  return a[3];
}
