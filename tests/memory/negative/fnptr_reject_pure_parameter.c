// expect: rejected cerastes-pure_function @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a `pure` function with a function pointer parameter
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE bool is_set(int (*f)(int))
{
  return f != NULL;
}

int use(int (*g)(int))
    CERASTES_REQUIRES(is_set(g))  // <- here
{
  return g != NULL;
}
