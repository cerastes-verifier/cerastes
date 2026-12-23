// expect: error null-dereference @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_global_array.c
// Pins: R12: its null element called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*table[2])(int);

int main(void)
{
  return table[0](1);  // <- here
}
