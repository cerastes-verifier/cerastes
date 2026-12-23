// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_cell.c
// Pins: 749: the cell is read without an atom
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int one(unop const *pp)
    CERASTES_REQUIRES(pp != NULL)
{
  if (*pp != NULL)  // <- here
  {
    return (*pp)(1);
  }
  return 0;
}

int main(void)
{
  unop a = inc;
  return one(&a) == 2;
}
