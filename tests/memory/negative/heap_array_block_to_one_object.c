// expect: error permission @ L21
// expect: error uninitialized @ L21
// mode: c23, c++20
// twin: tests/memory/heap_consume.c
// Pins: 0065 item 17 (rows that become reachable): an uncounted `owns_block(a)` keeps meaning ONE object: an n-slot block passed to a callee whose parameter is `owns_block(a)`: in a unit where `int` is array-allocated the call is `permission` ("passes `p`, which may be an array of objects, where one object is owned"), one error at the call; the callee is bodiless so nothing else is reported
// Pre-registered from record 0065 item 17 (trap 8: the internal rows a wrong program could reach), before any run; first-run correction: the block's slots are uninitialized, so `uninitialized` is also reported at the call (the callee needs the value of `*p`)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void dispose_one(int *a)
    CERASTES_REQUIRES(cerastes_owns_block(a));

int give_block(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  dispose_one(p);  // <- here
  return 0;
}
