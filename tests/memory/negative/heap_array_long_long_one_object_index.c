// expect: error out-of-bounds @ L23
// mode: c23, c++20
// twin: tests/memory/heap_array_long_beside_long_long.c
// Pins: 0065 item 16, trap T3 and record 0032 (unsound if missed): the one-object `long long` block keeps its own view although an n-slot `long` block shares its VIR type: `q[1] = 5` is outside the one object, `out-of-bounds`, one error (as heap_array_one_object_index.c for `int`)
// Pre-registered from record 0065 item 16 (T3), before any run; UNSURE only whether the array-allocated unit adds a `permission` error at the same line (heap_array_index_n.c)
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
  q[1] = 5;  // <- here
  long long s = p[n - 1] + *q;
  free(p);
  free(q);
  return s;
}
