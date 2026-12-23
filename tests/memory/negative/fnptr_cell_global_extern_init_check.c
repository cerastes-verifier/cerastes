// expect: error check @ L20
// mode: c23
// c-only: C++ externals are unknown in `main` (record 0041 item 3)
// twin: tests/memory/fnptr_cell_global_extern_init.c
// Pins: record 0076 item 9: the known value of a C external with an initializer is not null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int) = inc;

int main(void)
{
  CERASTES_CHECK(hook == NULL);  // <- here
  return hook == NULL;
}
