// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (c) (a count of 0 gives a block of length 0, as heap_array_zero_count.c): `n` is 0 (named by the precondition) and the block is freed; a second function loops over a block whose count may be 0 (no iteration, no access) and frees it
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: `free(p)` of a result that may be NULL or a block of length 0 (as heap_array_zero_count.c)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int empty_block(int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}

int maybe_empty(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *p = (char *)malloc(n);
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
