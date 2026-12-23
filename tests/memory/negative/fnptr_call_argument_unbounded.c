// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_call_nested.c
// Pins: record 0076 item 6: the result of a call through a plain type is any value of its type, also as an argument
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int argument(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return pos(f(x));  // <- here
}
