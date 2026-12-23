// expect: error uninitialized @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_heap_single.c
// Pins: C9.8: the heap cell is read before it is written
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int use(void)
{
  first_fn **p = (first_fn **)malloc(sizeof *p);
  if (p == NULL) {
    return 0;
  }
  int r = *p != NULL;  // <- here
  free(p);
  return r;
}
