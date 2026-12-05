// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_step_global_alias_loop.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning GLOBAL (`pp = &g`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is `main`'s end: the owning global is exempt at `main`'s return (P4417R0; owning_global_main_exit.c) only through its held ghost, which the alias store does not update, and the n-slot block's token is still held: `leak` at `main`'s closing brace, one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: THE MOST UNSURE ONE: if the exemption applies to a block stored through the alias (the held ghost is stale: false, so no exemption is expected) the program verifies, which would be an array held by a static owner and exempt at `main`'s end, harmless at run time but a stop to report; a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  int n = 4;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 1;
  }
  int **pp = &g;
  *pp = p;
  return 0;
}  // <- here
