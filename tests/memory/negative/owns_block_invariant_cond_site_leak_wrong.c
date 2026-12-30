// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/owns_block_invariant_cond_place.c
// Pins: the user's condition in the back-edge row's exemption of a written `owns_block` site read through a pointer: the loop writes a new block into `*pp` where `c == 0`, where the invariant carries none; without the condition the block is exempt and lost at the loop's head without a report
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace of the loop's body
#include <cerastes.h>
#include <stdlib.h>

void f(int **pp, int c)
    CERASTES_REQUIRES(cerastes_owns(*pp) && (c == 0 || *pp == NULL || cerastes_owns_block(*pp)))
    CERASTES_ENSURES(cerastes_owns(*pp) && (c == 0 || *pp == NULL || cerastes_owns_block(*pp)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(c == 0 || (*pp == NULL || cerastes_owns_block(*pp)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c == 0) {
      *pp = (int *)malloc(sizeof(int));
    }
    i += 1;
  }  // <- here
}
