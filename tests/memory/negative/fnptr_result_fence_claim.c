// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_result_fence.c
// Pins: R12: it returns null
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop pick(void)
    CERASTES_ENSURES(r, r != NULL)
{
  return NULL;  // <- here
}
