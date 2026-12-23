// expect: rejected cerastes-function_pointer_recursion @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_no_recursion.c
// Pins: R8: a function converted into a table it calls
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int walk(int n)
    CERASTES_REQUIRES(n >= 0)
{
  unop t[2] = {inc, walk};  // <- here
  return n > 0 ? t[1](n - 1) : t[0](n);
}

int main(void)
{
  return walk(3) == 2;
}
