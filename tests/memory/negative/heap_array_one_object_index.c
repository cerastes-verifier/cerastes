// expect: error out-of-bounds @ L18
// mode: c23, c++20
// twin: tests/memory/heap_array_one_and_n.c
// Pins: 0065 item 16, trap T3 (unsound if missed): one unit holds an n-slot `int` block and a one-object `int` block; the one-object call must keep its OWN view (`len == 1`), so a store at index 1 of the one-object block is outside it: if the view cache shared the array view (keyed by routine and pointee only), `p[1] = 5` would verify: here it fails at the store: `out-of-bounds`, one error, as today's build reports it for a unit with only the one-object block (probe one_object_index_today.c, both modes: `out-of-bounds: writes p[1] outside the object p points into`, no permission error)
// Pre-registered from record 0065 item 16 (T3), before any run; UNSURE only whether the array-allocated unit adds a permission error at the same line (heap_array_index_n.c); today's baseline without the n-slot block is the single out-of-bounds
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
  p[1] = 5;  // <- here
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
