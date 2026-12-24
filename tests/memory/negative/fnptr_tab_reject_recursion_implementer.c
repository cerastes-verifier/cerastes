// expect: rejected cerastes-function_pointer_recursion @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 items 7 and 21: an implementer of the type calls `t[0]`, and the table it is given holds the function that calls the type: a cycle
// Written at session 6 after Part T's code; the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

typedef void visit_fn(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

static void look(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1))
{
  if (t[0] != NULL) {
    [[maybe_unused]] int y = t[0](0);
  }
}

static int again(int x)
{
  visit_fn *v = look;  // <- here
  unop_fn *h[1] = {again};
  v(h);
  return x;
}

int use(int x)
{
  unop_fn *h[1] = {again};
  return h[0](x);
}
