// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_struct_copy.c
// Pins: record 0076 item 10: the copy of a structure reads every element of its table: a callee kept a.t[1]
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

struct tab
{
  unop t[2];
};

static void keep([[maybe_unused]] unop *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
}

int use(int x)
{
  struct tab a;
  a.t[0] = inc;
  a.t[1] = dec;
  keep(&a.t[1]);
  struct tab b = a;  // <- here
  return b.t[0](x);
}
