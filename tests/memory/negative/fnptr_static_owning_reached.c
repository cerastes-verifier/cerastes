// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_not_escaped.c
// Pins: record 0076 items 8 and "Not built" (until Part X): the owner has internal linkage, but an exported function reaches it, so it counts for an escaped function
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void inner(void)
{
  CERASTES_OWNING static int* p = NULL;  // <- here
  free(p);
  p = NULL;
}

void keep(void)
{
  inner();
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
