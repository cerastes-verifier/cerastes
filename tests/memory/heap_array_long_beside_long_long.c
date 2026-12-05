// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16 and 17 and record 0032 (`long` and `long long` share one VIR integer type): an n-slot `long` block beside a one-object `long long` block in one unit: the element type `long` is accepted for the count, and the one-object `long long` call keeps its own view (T3, the cache keyed by (routine, pointee, counted)) although the two pointees have one VIR type
// Pre-registered from record 0065 items 16 and 17 and record 0032, before any run; verifies in both modes; UNSURE: the array-allocated test is keyed by the VIR integer type, so the `long long` block is a place over `[0, len)` with `len == 1` and `free(q)` takes the length-generic rows (`len == 1` there)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

long long mix(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 7 || r == -1)
{
  long *p = (long *)malloc(n * sizeof(long));
  long long *q = (long long *)malloc(sizeof(long long));
  if (p == NULL || q == NULL) {
    free(p);
    free(q);
    return -1;
  }
  p[n - 1] = 3;
  *q = 4;
  long long s = p[n - 1] + *q;
  free(p);
  free(q);
  return s;
}
