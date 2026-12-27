// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_redeclared_spellings.c
// Pins: record 0076 item 12: the `requires` of the repeated typedef is asked at a call through it: a dropped contract would verify `h(0)`
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r == x);
typedef int stride_fn(int y) CERASTES_REQUIRES(y > 0) CERASTES_ENSURES(q, q == y);
typedef step_fn *handler;
typedef stride_fn *handler;
typedef step_fn(*handler);

int use(handler h)
    CERASTES_REQUIRES(h != NULL)
{
  return h(0);
}
