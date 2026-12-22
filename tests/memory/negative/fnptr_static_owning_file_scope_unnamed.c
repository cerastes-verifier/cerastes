// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_file_scope.c
// Pins: record 0076 "Not built": at file scope a contract has to name the variable: without one the function holds nothing of it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int* p = NULL;

void keep(void)
{
  free(p);  // <- here
  p = NULL;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
