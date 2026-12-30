// expect: error leak @ L23
// mode: c23, c++20
// twin: tests/memory/heap_loop_written_site_guard.c
// Pins: the user's condition in the back-edge row's exemption of a written `owns_block` site of a pointer variable: where `c == 0` the invariant carries no block, so the block the body puts into `p` is reported; without the condition it is exempt and lost at the loop's head
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace of the loop's body
#include <cerastes.h>
#include <stdlib.h>

void f(int *p, int c)
    CERASTES_REQUIRES(c == 0 && (c == 0 || cerastes_owns_block(p)))
{
  (void)c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c == 0 || (p == NULL || cerastes_owns_block(p)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p = (int *)malloc(sizeof(int));
    if (p != NULL) {
      *p = i;
    }
    i += 1;
  }  // <- here
}
