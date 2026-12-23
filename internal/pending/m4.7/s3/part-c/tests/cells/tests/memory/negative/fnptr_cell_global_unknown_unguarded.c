// expect: error null-dereference @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_unknown.c
// Pins: record 0076 item 9: the unknown global may be null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int (*hook)(int);

int main(void)
{
  return hook(1) > 0;  // <- here
}
