// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23
// c-only: C++ forbids taking the address of `main`
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 Not built: a designator of `main` in a static initializer (the static reader applies the same refusals as the others)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int main(void);

static int (*hook)(void) = main;  // <- here

int main(void)
{
  return hook == NULL;
}
