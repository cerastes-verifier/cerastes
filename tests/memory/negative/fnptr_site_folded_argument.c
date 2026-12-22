// expect: error function-type:precondition @ L24
// mode: c23
// c-only: C++ keeps the tree of `&*f`
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4: C folds `&*pos` in an argument before any tree is kept, and it is read as `pos`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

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
  return apply(&*pos, 1);  // <- here
}
