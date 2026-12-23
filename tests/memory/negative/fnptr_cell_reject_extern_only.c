// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_unknown.c
// Pins: C9.1: a global function pointer defined in another file is refused, as a global of any type is
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

extern int (*hook)(int);  // <- here

int use(void)
{
  return hook != NULL ? hook(1) : 0;
}
