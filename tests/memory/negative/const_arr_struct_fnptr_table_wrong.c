// expect: error postcondition @ L32
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_fnptr_table.c
// Pins: a wrong value of a member of a `const` array of structures that hold a callback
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

static struct cmd const cmds[2] = {{1, inc}, {2, dec}};

int use(void)
    CERASTES_ENSURES(r, r == 2)
{
  return cmds[0].id;  // <- here
}
