// expect: rejected cerastes-unsupported_expression @ L29
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_replace.c
// Pins: 0087 item 4: a member whose pointee has an `owning` member of its own is refused with the new text ("... where `*v->data` has the `owning` member `x` ... do not take the address of `v` (decision 0087 item 4)")
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
struct node {
  struct buf *next CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct node *v CERASTES_OWNING = (struct node *)calloc(1, sizeof(struct node));
  if (v == NULL) {
    return 0;
  }
  struct node **pv = &v;
  if (*pv == NULL) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->next == NULL || cerastes_owns_block(v->next))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (v != NULL) {
    free(v->next);
    free(v);
  }
  return 0;
}
