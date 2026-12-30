// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_const_array_pointer_read.c
// Pins: 0087 item 5: the loop writes through a cast pointer into the `const` array, which no share allows: `permission` at the write (before: an internal error)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  int *c = (int *)&K[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *c = 9;  // <- here
    i += 1;
  }
  CERASTES_CHECK(K[1] == 2);
  return 0;
}

// A heap call in the unit: without one there was no internal error.
void u_heap(void)
{
  int *p = (int *)malloc(sizeof(int));
  free(p);
}
