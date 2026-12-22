// expect: rejected cerastes-unsupported_type @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_plain_types.c
// Pins: record 0076 item Not built: `owning` in a written function pointer's parameter list
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void (*f)(int *p CERASTES_OWNING))  // <- here
{
  return f != NULL;
}
