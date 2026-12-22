// expect: rejected cerastes-predicate @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a predicate with a function pointer parameter
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PREDICATE bool is_set(int (*f)(int))  // <- here
{
  return f != NULL;
}

int use(int (*g)(int))
    CERASTES_REQUIRES(is_set(g))
{
  return g != NULL;
}
