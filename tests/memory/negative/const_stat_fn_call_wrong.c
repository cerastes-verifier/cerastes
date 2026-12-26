// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_call.c
// Pins: the value of a `static const` function-pointer local is `dec`: a claim of `inc` fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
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

int by_local(void)
{
  static unop const h = dec;
  CERASTES_CHECK(h == inc);  // <- here
  return h(1);
}

int main(void)
{
  int v = inc(0);
  return v - v;
}
