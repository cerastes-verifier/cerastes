// expect: rejected cerastes-unsupported_expression @ L25
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_replace.c
// Pins: 0087 item 4: no `owns(*v)` for an address-taken owner: the written block site stands alone (question 2307) ("an `owns_block` atom of something other than a pointer parameter ...")
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  if (*pv == NULL) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || cerastes_owns(*v))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
