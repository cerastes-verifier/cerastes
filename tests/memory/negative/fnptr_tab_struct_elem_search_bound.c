// expect: error out-of-bounds @ L44
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_struct_elem_search.c
// Pins: R4: the search runs one element past the table
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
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

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

struct cmd
{
  int id;
  unop run;
};

static struct cmd cmds[3] = {{1, inc}, {2, dec}, {3, neg}};

static int dispatch(int id, int x)
    CERASTES_REQUIRES(cerastes_reads(cmds))
    CERASTES_ENSURES(cerastes_reads(cmds))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i <= 3)
  {
    if (cmds[i].id == id && cmds[i].run != NULL)  // <- here
    {
      return cmds[i].run(x);
    }
    i++;
  }
  return 0;
}

int main(void)
{
  return dispatch(2, 1) == 7;
}
