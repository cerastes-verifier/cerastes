// expect: rejected cerastes-unsupported_type @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_nothing.c
// Pins: record 0076 "Not built" (M8): a function type with a `K **` parameter has no signature a contract can use
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

typedef void visit_fn(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

void run(visit_fn *v)  // <- here
    CERASTES_REQUIRES(v != NULL);

static void look(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1))
{
  (void)t;
}

static int handler(int x)
{
  run(look);
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};
  return h[0] != NULL;
}
