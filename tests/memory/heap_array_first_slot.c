// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16 and 17 (H1): the smallest n-slot block, `n` a parameter with `1 <= n`: the first slot is written and read, then `free(p)` (the length-generic free rows, one marked range row per field over `[0, len(block_of(p)))`); the block is held by a plain pointer local, never by an owner (record 0065, "Owners never hold an array": the owning-local form is the must-fail heap_array_store_owning_local.c)
// Pre-registered from record 0065 items 16 and 17, before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  int v = p[0];
  free(p);
  return v;
}
