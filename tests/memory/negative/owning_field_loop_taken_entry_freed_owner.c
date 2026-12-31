// expect: error permission @ L33
// c-only: C++ reports the error at the loop's first annotation, where a loop's position begins there (owning_field_loop_taken_entry_freed_owner_cpp.cpp)
// twin: tests/memory/owning_field_loop_taken_data.c
// Pins: 0087 item 4: `v` freed before the loop, a mapped row at the entry (asked for by the mutation lane)
// Expected from record 0087 item 4 and the loop's owner rows: permission at the loop (in C, the `while`)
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
    free(v);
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
