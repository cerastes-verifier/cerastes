// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_call.c
// Pins: M8: the contract of a function with no body names a `const` function pointer: a trusted contract would read cells it holds nothing of
// From Audit G1's probes (record 0078 item 4, Part G1)
#include <cerastes.h>
#include <stddef.h>

typedef int (*op)(int);

static int inc(int x)
{
  return x < 10 ? x + 1 : 0;
}

static op const hook = inc;

int ext(void)
    CERASTES_ENSURES(r, hook == inc);  // <- here

int main(void)
{
  int v = ext();
  return v - v;
}
