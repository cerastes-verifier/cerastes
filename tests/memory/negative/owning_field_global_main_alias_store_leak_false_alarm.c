// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/owning_field_global_main.c
// Pins: the "`main` holds the block through this owner" guard of the exemption of an owning leaf of a struct global, as a PIN OF A FALSE ALARM: the program is right (`g.data`, an owner with static storage, keeps its block when `main` ends: memory.adoc, "The end of `main`"); fails closed (0054 item 5, 0055 item 4). The store through the `int **` alias does not update the ghost by which the tool knows that `main` holds the block through `g.data`, so it is a `leak`. Way out: store by name, `g.data = ...` (../owning_field_global_main.c). The pin still holds the guard: without it the leaf's value is exempt whatever put it there
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace of `main`
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int *view;
};

static struct buf g = { NULL, NULL };

int main(void)
{
  int **pd = &g.data;
  *pd = (int *)malloc(sizeof(int));
  return 0;
}  // <- here
