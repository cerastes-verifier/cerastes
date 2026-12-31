// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 4: a second `owning` member named by its own clause and written through in the loop (short form of tests/long/memory/owning_field_loop_taken_second.c)
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
  int *aux CERASTES_OWNING;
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
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  v->aux = (int *)malloc(sizeof(int));
  if (v->aux != NULL) {
    *v->aux = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_INVARIANT(v == NULL || v->aux == NULL || cerastes_owns_block(v->aux))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && v->aux != NULL) {
      *v->aux = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v->aux);
    free(v);
  }
  return 0;
}

int main(void)
{
  (void)f();
  return 0;
}
