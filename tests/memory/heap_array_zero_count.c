// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 16 (a count of zero gives a block of length zero, C23 7.24.3: null, or a pointer that is not used to access an object): `n` is zero (named by the precondition, so a non-constant count), the result is tested for nothing and freed (`free` of null or of a block of length zero); the second function loops over a block whose count may be zero (no iteration, no access) and frees it
// Pre-registered from record 0065 items 16, 17 and 19, before any run; verifies in both modes; UNSURE: `free(p)` of a result that may be null OR a zero-length block (free's requires is `p == NULL || owns_block`: the length-generic range row over `[0, 0)` is empty)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int empty_block(int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

int maybe_empty(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
  free(p);
  return 0;
}
