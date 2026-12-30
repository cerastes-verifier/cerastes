// expect: error leak @ L29
// mode: c23, c++20
// twin: tests/memory/owning_field_global_pointer_main.c
// Pins: the `offset_of == 0` conjunct of the exemption of an owning field reached through an owning global pointer (0059 item 10): `gp->data` is left one past its `int` through an alias, so the field holds no start of a block; without the conjunct the block is exempt and nothing is reported
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace of `main`
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int *view;
};

CERASTES_OWNING static struct buf *gp = NULL;

int main(void)
{
  gp = (struct buf *)calloc(1, sizeof(struct buf));
  if (gp == NULL) {
    return 1;
  }
  gp->data = (int *)malloc(sizeof(int));
  if (gp->data != NULL) {
    int **pd = &gp->data;
    int *past = *pd + 1;
    *pd = past;
  }
  return 0;
}  // <- here
