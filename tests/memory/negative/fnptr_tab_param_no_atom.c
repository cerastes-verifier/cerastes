// expect: error lifetime @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 item 21: a type with a table parameter and no atom over it grants nothing of the table: the implementer's read of `t[0]` is refused (`lifetime`: nothing says that the table is alive)
// Written at session 6 after Part T's code; the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

[[maybe_unused]] static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

typedef int first_fn(unop_fn *const *t)
    CERASTES_REQUIRES(t != NULL);

static int first(unop_fn *const *t)
    CERASTES_REQUIRES(t != NULL)
{
  return t[0](1);  // <- here
}

int use(void)
{
  unop_fn *tab[1] = {inc};
  first_fn *g = first;
  return g(tab);
}
