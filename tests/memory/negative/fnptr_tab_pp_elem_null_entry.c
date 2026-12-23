// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_pp_elem.c
// Pins: R2: an element of the array of `K **` is null and dereferenced
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  unop a = inc;
  unop *t[2] = {&a};
  return (*t[i])(x) > 0;  // <- here
}
