// expect: error function-type @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: an implementer that frees what the type does not give it
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

#include <stdlib.h>

void destroy(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}

int use(void)
{
  void (*f)(int *) = destroy;  // <- here
  return f != NULL;
}
