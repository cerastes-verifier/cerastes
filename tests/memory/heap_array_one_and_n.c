// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16 and 17 (trap T3): one unit holds a one-object `int` block (`malloc(sizeof(int))`) and an n-slot `int` block (`malloc(n * sizeof(int))`): the view cache is keyed by (routine, pointee, counted) and the pointee `int` is array-allocated in the unit, so BOTH calls get their own view (the one-object call keeps `len == 1`, the array call `len == n`) and both `free`s the length-generic rows; neither block is mistaken for the other
// Pre-registered from record 0065 items 16 and 17, before any run; verifies in both modes; UNSURE: the one-object block's `*p` read after the array-allocated rule (item 19: every holder of an array-allocated type takes the length-generic place: the one-object block is a place over `[0, len)` with `len == 1`)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int one(void)
    CERASTES_ENSURES(r, r == 3 || r == -1)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 3;
  int v = *p;
  free(p);
  return v;
}

int many(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  int *q = (int *)malloc(n * sizeof(int));
  if (q == NULL) {
    return -1;
  }
  q[0] = 4;
  int w = q[0];
  free(q);
  return w;
}

int both(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 7 || r == -1)
{
  int *p = (int *)malloc(sizeof(int));
  int *q = (int *)malloc(n * sizeof(int));
  if (p == NULL || q == NULL) {
    free(p);
    free(q);
    return -1;
  }
  *p = 3;
  q[n - 1] = 4;
  int s = *p + q[n - 1];
  free(p);
  free(q);
  return s;
}
