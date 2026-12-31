// expect: error out-of-bounds @ L30
// mode: c23, c++20
// twin: tests/memory/loop_global_array_part_heap.c
// Pins: a range over the array part of a structure global beside a `malloc`ed array in one loop (record 0085 item 1; S11 shape); the block has one element less than the loop writes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s {
  int n;
  int a[4];
};

struct s gs;

int f(void)
    CERASTES_REQUIRES(cerastes_owns(gs.a))
    CERASTES_ENSURES(r, cerastes_owns(gs.a))
{
  int n = 3;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    gs.a[i] = i;
    p[i] = gs.a[i];
    i++;
  }
  free(p);
  return 0;
}
