// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_atoms.c
// Pins: record 0076 item 9: two functions of one signature have two numbers: the `ensures` naming `inc` fails for `dec`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int install(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns(s->cb))
    CERASTES_ENSURES(r, cerastes_owns(s->cb) && s->cb == inc)
{
  s->cb = dec;
  return 0;  // <- here
}

int use(void)
{
  struct ops a = {inc, 0};
  return install(&a) + a.k;
}
