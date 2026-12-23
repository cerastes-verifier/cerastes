// expect: rejected cerastes-ghost @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_loop.c
// Pins: record 0076 Not built: a function-pointer value in ghost code, the parameter's null test included (accepted on this branch since Part A, never on main)
#include <cerastes.h>
#include <stddef.h>

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  CERASTES_GHOST(int k = f != NULL);  // <- here
  return f(0);
}
