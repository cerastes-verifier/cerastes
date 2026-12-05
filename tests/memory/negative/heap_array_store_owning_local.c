// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/heap_array_first_slot.c
// Pins: 0065 items 17 and 18 ("Owners never hold an array"): an n-slot block stored into an owning LOCAL: `permission` at the initializer ("owning `q` receives the start of an array: an owner holds one object (an owner of an array: M8)"), one error; the plain-local form is heap_array_first_slot.c (the owning-local half of the drafted positive moved here)
// Pre-registered from record 0065 items 17 and 18, before any run; permission at the initializer, one error; UNSURE: whether the failed value row ends the path (no `leak`, no `invalid-free` for the `free(q)` after it), as for the existing owning_local_stack_address.c
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int owned_first_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 5)
{
  CERASTES_OWNING int *q = (int *)malloc(n * sizeof(int));  // <- here
  if (q == NULL) {
    return -1;
  }
  q[n - 1] = 5;
  int v = q[n - 1];
  free(q);
  return v;
}
