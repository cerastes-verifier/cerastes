// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/ptr_step_main_alias_loop.c
// Pins: the `offset_of == 0` conjunct of `main`'s exemption of an owning global (0059 item 10): `g` is left one past its `int` through an alias, so it holds no start of a block and the block stays with nobody who can release it; without the conjunct the block is exempt and nothing is reported
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace of `main`
#include <cerastes.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return 1;
  }
  int **pp = &g;
  int *past = *pp + 1;
  *pp = past;
  return 0;
}  // <- here
