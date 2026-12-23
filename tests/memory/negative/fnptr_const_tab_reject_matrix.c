// expect: rejected cerastes-unsupported_type @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_global.c
// Pins: R7 D1: a `const` matrix of function pointers (S15)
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

static unop const m[2][2] = {{inc, dec}, {dec, inc}};  // <- here

int use(int i)
{
  return m[i][0] != NULL;
}
