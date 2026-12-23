// expect: error precondition @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_auto.c
// Pins: record 0076 items 1 and 6: `auto p = q;` keeps the contract of `q`'s type: the call that breaks its `requires` fails
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100);

int contract(limit_fn *q)
    CERASTES_REQUIRES(q != NULL)
{
  auto p = q;
  return p(100);  // <- here
}
