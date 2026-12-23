// expect: rejected cerastes-function_pointer_recursion @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_global_not_held.c
// Pins: S4: a declared-only function whose contract names a global table that holds the caller
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

unop gt[2];

void run(void)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(cerastes_reads(gt));

static int f(int x)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(cerastes_reads(gt))
{
  run();
  return x;
}

int main(void)
{
  gt[0] = f;  // <- here
  return f(inc(0));
}
