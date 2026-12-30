// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: a loop reads through a local pointer into a `const` array in a unit with a heap call, and the array's share is asked once (before: an internal error)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  const int *c = &K[1];
  int i = 0;
  int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= t && t <= i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*c == 2) {
      t += 1;
    }
    i += 1;
  }
  return t - t;
}

// A heap call in the unit: without one there was no internal error.
void u_heap(void)
{
  int *p = (int *)malloc(sizeof(int));
  free(p);
}
