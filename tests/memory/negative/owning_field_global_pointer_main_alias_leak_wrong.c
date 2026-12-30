// expect: error leak @ L24
// mode: c23, c++20
// twin: tests/memory/owning_field_global_pointer_main.c
// Pins: the guard of the exemption of an owning field reached through an owning global pointer (0055 item 5): `gp` is pointed at the global `g` through an alias, so `gp` owns neither `g` nor what `g.data` holds, and the block stored there through a second alias is reported; without the guard `gp->data` is exempt whoever owns `gp`. The program breaks the value rule at `*pp = &g` (memory.adoc: an owner is given the start of an allocation the function holds whole, or null), which a store through an alias does not check: by name, `gp = &g` is `permission`. The `leak` itself is strict (0054 item 5, 0055 item 4): `g.data`, an owner with static storage, holds the block, and stored by name it would be exempt
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace of `main`
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int *view;
};

static struct buf g = { NULL, NULL };
CERASTES_OWNING static struct buf *gp = NULL;

int main(void)
{
  struct buf **pp = &gp;
  *pp = &g;
  int **pd = &g.data;
  *pd = (int *)malloc(sizeof(int));
  return 0;
}  // <- here
