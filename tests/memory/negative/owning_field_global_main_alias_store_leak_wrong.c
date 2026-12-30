// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/owning_field_global_main.c
// Pins: the "`main` holds the block through this owner" guard of the exemption of an owning leaf of a struct global: the block is stored into `g.data` through an `int **` alias, so `g` does not own it and it is reported; without the guard the leaf's value is exempt whatever put it there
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
