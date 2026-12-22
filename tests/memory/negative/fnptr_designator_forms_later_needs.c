// expect: error function-type:precondition @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_designator_forms.c
// Pins: record 0076 item 4, 5: the conversion written `(later)` before the definition of a `static` function is read
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

static int later(int x)
    CERASTES_REQUIRES(x > 0);

int use(int x)
{
  int (*q)(int) = (later);  // <- here
  return apply(q, x);
}

static int later(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}
