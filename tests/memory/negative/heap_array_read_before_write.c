// expect: error uninitialized @ L18
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 items 16 and 17 and 0047 item 8: a read of an n-slot block's first slot before any write: `malloc`'s flags are unknown, so `uninitialized` at the read, one error (the ensures holds of any value, as in heap_read_before_write.c)
// Pre-registered from record 0065 item 16 (the flags of the quantified lines are unknown), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r <= 2147483647)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int v = p[0];  // <- here
  free(p);
  return v;
}
