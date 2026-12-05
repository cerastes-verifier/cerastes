// expect: error permission @ L21
// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/owning_field_lifecycle.c
// Pins: 0065 items 17 and 18 ("Owners never hold an array"): an n-slot block stored into an owning MEMBER (`int *data CERASTES_OWNING`): `permission` at the store ("owning `b->data` receives the start of an array: an owner holds one object (an owner of an array: M8)"), one error
// Pre-registered from record 0065 items 17 and 18, before any run; permission at the assignment through `b->data`; UNSURE as for the global
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int len;
};

void regrow(struct buf *b, int n)
    CERASTES_REQUIRES(cerastes_owns(*b) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*b))
{
  free(b->data);
  b->data = (int *)malloc(n * sizeof(int));  // <- here
}  // <- here
