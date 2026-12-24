// expect: rejected cerastes-function_pointer_recursion @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_nothing.c
// Pins: record 0076 items 7, 8 and 21: `handler` calls the declared-only `run`, whose type grants a table of its own type: a cycle
// Changed at session 6: the pin was "no signature a contract can use" before item 21 (the program is the same)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

typedef void visit_fn(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

void run(visit_fn *v)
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
  unop_fn *h[1] = {handler};  // <- here
  return h[0] != NULL;
}
