// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_result_pick.c
// Pins: R9: one path returns null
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

static unop pick(int k)
    CERASTES_ENSURES(r, r != NULL)
{
  if (k > 0)
  {
    return inc;
  }
  return k < 0 ? dec : NULL;  // <- here
}

int main(void)
{
  int a = pick(1)(5);
  int b = (*pick(0))(5);
  return a > b;
}
