// expect: rejected cerastes-spec_call_in_code @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 Not built: a designator of a `pure` function in a static initializer (the front end refuses it, as in a local's initializer: seen with cerastes-fe)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE bool positive(int x)
{
  return x > 0;
}

static bool (*hook)(int) = positive;  // <- here

int use(void)
{
  return hook != NULL;
}
