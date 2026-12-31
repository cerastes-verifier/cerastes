// expect: error permission @ L32
// expect: error leak @ L43
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_data.c
// Pins: 0087 item 4: `v->data` is freed before the loop and the clause claims it at the entry (asked for by the mutation lane)
// Expected from record 0087 item 4: permission at the clause (the claim at the entry); leak at the end of the body, which under the
// claim begins the first iteration with the block of `v->data` and frees `v` alone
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
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  if (v != NULL) {
    free(v->data);
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || i != 0 || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->n = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v);
  }
  return 0;
}
