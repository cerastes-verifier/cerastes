// expect: rejected cerastes-unsupported_type @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp_sites.c
// Pins: C9.3: an array of `K **` is refused (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (**t[2])(int) = {NULL, NULL};  // <- here
  return t[0] != NULL;
}
