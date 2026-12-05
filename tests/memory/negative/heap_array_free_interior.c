// expect: error invalid-free @ L20
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 items 6, 17 and trap T6 (`tok_slot` ignores the offset): `free(p + 1)` of an n-slot block is not the start of an allocation: `invalid-free` at the offset row of the call, one error (the failed row ends the path, so no leak)
// Pre-registered from record 0065 items 17 and 18 (the free rows), before any run: invalid-free at the call, one error, as e2_double_free_fail.vpr's offset row
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  int v = p[0];
  free(p + 1);  // <- here
  return v;
}
