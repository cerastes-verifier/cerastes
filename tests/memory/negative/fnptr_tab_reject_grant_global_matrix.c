// expect: rejected cerastes-function_pointer_recursion @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_global_not_held.c
// Pins: S4: a declared-only function whose contract names a global matrix
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

unop gm[2][2];

void run(void)
    CERASTES_REQUIRES(cerastes_reads(gm))
    CERASTES_ENSURES(cerastes_reads(gm));

static int f(int x)
    CERASTES_REQUIRES(cerastes_reads(gm))
    CERASTES_ENSURES(cerastes_reads(gm))
{
  run();
  return x;
}

int main(void)
{
  gm[1][0] = f;  // <- here
  return f(inc(0));
}
