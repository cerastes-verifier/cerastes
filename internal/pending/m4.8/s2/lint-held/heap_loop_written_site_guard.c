// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0054 item 4: a loop whose invariant holds a pointer parameter's block only where `c != 0`; where `c == 0` the body releases what it allocates before the iteration ends
// Pre-registered (M4.8 session 2), before this file's first run: verified in both modes
#include <cerastes.h>
#include <stdlib.h>

void f(int *p, int c)
    CERASTES_REQUIRES(c == 0 && (c == 0 || cerastes_owns_block(p)))
{
  (void)c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c == 0 || (p == NULL || cerastes_owns_block(p)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p = (int *)malloc(sizeof(int));
    if (p != NULL) {
      *p = i;
    }
    free(p);
    p = NULL;
    i += 1;
  }
}
