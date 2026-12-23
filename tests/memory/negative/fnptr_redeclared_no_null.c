// expect: error null-dereference @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_redeclared.c
// Pins: record 0076 item 1, 6: `K p` is a pointer, so the call has the `fp != NULL` row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop(int);

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply_adjusted(unop f, int x);

int apply_adjusted(unop *f, int x)
{
  return f(x);  // <- here
}

int use(int x)
{
  return apply_adjusted(inc, x);
}
