// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_nothing.c
// Pins: R8: the declared-only function's own `requires` still binds
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

void fire(unop_fn **t, int n)
    CERASTES_REQUIRES(n >= 0);

static int handler(int x)
{
  unop_fn *t[1] = {NULL};
  fire(t, -1);  // <- here
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};
  return h[0] != NULL;
}
