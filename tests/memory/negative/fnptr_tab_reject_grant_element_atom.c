// expect: rejected cerastes-function_pointer_recursion @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_nothing.c
// Pins: S4: a declared-only function whose atom reaches the table is refused: one element
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void fire(unop *t)
    CERASTES_REQUIRES(cerastes_reads(t[1]))
    CERASTES_ENSURES(cerastes_reads(t[1]));

static int handler(int x)
{
  unop t[2] = {NULL, NULL};
  t[1] = handler;  // <- here
  fire(t);
  return x;
}

int main(void)
{
  return handler(inc(0));
}
