// expect: error function-type:postcondition @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_ct_struct_elem.c
// Pins: R3 advisor (c): a wrong callback in a static array of structures, reported at its line
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100);

static int up(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return 2 * x;
}

struct cmd
{
  int id;
  step_fn *run;
};

struct cmd cmds[2] = {{1, up},
                      {2, twice}};  // <- here
