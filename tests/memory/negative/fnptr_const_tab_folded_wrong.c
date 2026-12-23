// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_folded.c
// Pins: R7: the folded element is not the other function
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const table[2] = {inc, dec};
static unop copy = NULL;

int main(void)
{
  copy = table[1];
  CERASTES_CHECK(copy == inc && table[1] != NULL);  // <- here
  return copy != NULL && table[1](5) == 4;
}
