// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_call.c
// Pins: M8 (record 0075 item 11): a `const` function pointer under `cerastes_old`
// From Audit G1's probes (record 0078 item 4, Part G1)
#include <cerastes.h>
#include <stddef.h>

typedef int (*op)(int);

static int inc(int x)
{
  return x < 10 ? x + 1 : 0;
}

static op const hook = inc;

int f(void)
    CERASTES_ENSURES(r, cerastes_old(hook) == hook)  // <- here
{
  return 0;
}

int main(void)
{
  return f();
}
