// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_peer.c
// Pins: 0087 item 4: `v` is freed and not replaced: the written clause reads through the freed pointer at the end of the iteration
// Pre-registered from record 0087 item 4: permission at the loop body's closing brace
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
  struct buf *peer;
};

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v);
    }
    if (i > 100) {
      *pv = NULL;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}

int main(void)
{
  (void)f();
  return 0;
}
