// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_global.c
// Pins: D1: the value of the other row is claimed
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

static unop m[2][2] = {{inc, dec}, {dec, inc}};

int main(void)
{
  CERASTES_CHECK(m[1][0] == inc && m[1][1] == inc);  // <- here
  return m[1][0](1) == 7;
}
