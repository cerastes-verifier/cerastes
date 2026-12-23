// expect: rejected cerastes-old_outside_ensures @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item 1: a type's clauses are checked as a function's are: `cerastes_old` in the `requires` of a type that is called through is refused
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(cerastes_old(x) >= 0);  // <- here

int call(limit_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
