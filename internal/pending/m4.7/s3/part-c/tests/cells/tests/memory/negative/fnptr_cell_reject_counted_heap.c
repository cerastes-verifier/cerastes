// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 Not built: a counted heap block of function pointers (UNSURE: the tag; as `reject_malloc_count_pointer.c`)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int unop_fn(int);

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  unop_fn **p = (unop_fn **)calloc(n, sizeof(unop_fn *));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}
