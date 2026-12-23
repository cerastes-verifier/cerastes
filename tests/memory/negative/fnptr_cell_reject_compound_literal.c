// expect: rejected cerastes-unsupported_type @ L22
// c-only: C++ has no compound literal
// mode: c23
// twin: tests/memory/fnptr_cell_heap_single.c
// Pins: C9.8: a block-scope compound literal of a function pointer stays refused (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

int use(void)
{
  first_fn **p = &(first_fn *){zero};  // <- here
  return p != NULL;
}
