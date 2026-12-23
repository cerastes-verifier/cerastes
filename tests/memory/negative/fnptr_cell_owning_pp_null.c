// expect: error null-dereference @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_owning_pp.c
// Pins: C9.6: the `owning` `K **` parameter may be null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

void clear(CERASTES_OWNING first_fn **pp)
{
  *pp = NULL;  // <- here
}
