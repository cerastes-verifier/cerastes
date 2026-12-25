// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: `cerastes_owns_block(p)` in a loop invariant over a pointer to `const`: the block is written through a cast in the loop and freed after it
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  const int *p = (const int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *(int *)p = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns_block(p))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
    *(int *)p = i;
  }
  free((void *)p);
  return i;
}
