// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_array.c
// Pins: R12: its null element called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*table[2])(int) = {NULL, NULL};
  return table[0](1);  // <- here
}
