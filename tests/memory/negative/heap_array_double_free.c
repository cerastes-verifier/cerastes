// expect: error invalid-free @ L21
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 item 17 and 0047 item 6: the second `free` of an n-slot block finds no token: `invalid-free` at the second call, one error
// Pre-registered from record 0065 item 17, before any run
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
  free(p);  // <- here
  return v;
}
