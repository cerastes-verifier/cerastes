// expect: error function-type:precondition @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4, 5: the conversion site of an argument is read: the implementer needs `x > 0`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(void)
{
  return apply(pos, 1);  // <- here
}
