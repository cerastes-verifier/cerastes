// expect: rejected cerastes-unsupported_type @ L28
// expect: rejected cerastes-unsupported_expression @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_struct_elem_search.c
// Pins: R7: a `const` array of structures that hold a callback (S15) (pre-registered before Part R's code)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct cmd
{
  int id;
  unop run;
};

static struct cmd const cmds[2] = {{1, inc}, {2, dec}};  // <- here

int use(void)
{
  return cmds[0].id;
}
