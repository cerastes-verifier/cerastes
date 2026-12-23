// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_call_spellings.c
// Pins: record 0076 item 6: `(**f)(x)` with `f` a pointer to a function type
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return (**f)(x);  // <- here
}
