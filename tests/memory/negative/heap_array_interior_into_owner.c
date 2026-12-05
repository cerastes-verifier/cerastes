// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 item 18 (an owner never holds an interior pointer, now for n-slot blocks): `CERASTES_OWNING int *q = p + 1;` where `p` holds an n-slot block: the owning local's value row (null or the start of a block whose token the function holds, and now not an array) fails at the initializer: `permission`, one error
// Pre-registered from record 0065 item 18, before any run; permission at the initializer; UNSURE whether the end of scope then adds a `leak` for `q` or `p` (the failed value row ends the path in the existing test owning_local_stack_address.c); `p` is freed after it to keep the leak out of the way
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int interior(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1 || r == -2)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  CERASTES_OWNING int *q = p + 1;  // <- here
  if (q == NULL) {
    return -2;
  }
  free(p);
  return 0;
}
