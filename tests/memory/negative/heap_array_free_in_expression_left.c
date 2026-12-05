// expect: error unsequenced @ L20
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 item 17, trap T2 (the other evaluation order): `(free(p), 0) + p[1]`: `unsequenced` at the expression, one error
// Pre-registered from record 0065 item 17 (T2), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r <= 2147483647)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  p[1] = 1;
  int v = (free(p), 0) + p[1];  // <- here
  return v;
}
