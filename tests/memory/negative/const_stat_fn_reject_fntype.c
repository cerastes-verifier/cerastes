// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_call.c
// Pins: M8: the contract of a function type names a `const` function pointer: a function of another unit converted to it would read cells it holds nothing of
// From Audit G1's probes (record 0078 item 4, Part G1)
#include <cerastes.h>
#include <stddef.h>

typedef int (*op)(int);

static int inc(int x)
{
  return x < 10 ? x + 1 : 0;
}

static op const hook = inc;

typedef int checked(int x)
    CERASTES_REQUIRES(hook == inc);  // <- here

static int use(checked *f)
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}

static int impl(int x)
{
  return x < 10 ? x : 0;
}

int main(void)
{
  int v = use(impl);
  return v - v;
}
