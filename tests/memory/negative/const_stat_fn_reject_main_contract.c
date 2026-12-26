// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_call.c
// Pins: M8: `main`'s contract names a `const` function pointer (`main` holds it from `program_start`, not from its contract)
// From Audit G1's probes (record 0078 item 4, Part G1)
#include <cerastes.h>
#include <stddef.h>

typedef int (*op)(int);

static int inc(int x)
{
  return x < 10 ? x + 1 : 0;
}

static op const hook = inc;

int main(void)
    CERASTES_ENSURES(r, hook == inc)  // <- here
{
  return 0;
}
