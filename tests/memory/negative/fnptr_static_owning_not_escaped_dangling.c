// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_not_escaped.c
// Pins: record 0054 item 5 beside record 0076: the accepted owner is still checked: it frees the block and returns with the `static` local not null
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

static void keep(void)
{
  CERASTES_OWNING static int* p = NULL;
  free(p);
}  // <- here

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}

int main(void)
{
  keep();
  return use(inc);
}
