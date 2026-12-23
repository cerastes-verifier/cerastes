// expect: rejected cerastes-function_pointer_recursion @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_result_pick.c
// Pins: S4: a recursion through a function-pointer result is refused: the result through a local
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int f(int x);

static unop pick(void)
    CERASTES_ENSURES(r, r != NULL)
{
  return f;  // <- here
}

static int f(int x)
{
  unop p = pick();
  return p(x);
}

int main(void)
{
  return f(inc(0));
}
