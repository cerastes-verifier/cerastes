// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_not_escaped.c
// Pins: record 0076 "Not built" (until Part X): an `owning` `static` local of an exported function in a unit that calls through a pointer: the trusted method would hand its block over and nothing could say which block comes back
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int keep(void)
{
  CERASTES_OWNING static int* p = NULL;  // <- here
  free(p);
  p = NULL;
  return 0;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
