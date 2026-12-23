// expect: rejected cerastes-function_pointer_recursion @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item 7: a function passes itself to a function that calls its argument
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int down(int x)
{
  if (x <= 0) {
    return 0;
  }
  return apply(down, x - 1);  // <- here
}
