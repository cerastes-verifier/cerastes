// expect: error check @ L28
// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/const_arr_rows_fnptr.c
// Pins: a function pointer cell claimed to be the other function, and the zero-filled cell claimed non-null
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

#include <limits.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const M[2][2] = {{inc, dec}, {dec}};

static int listed(void)
{
  CERASTES_CHECK(M[1][0] == inc);  // <- here
  return M[1][0] != NULL ? 0 : 1;
}

int main(void)
{
  CERASTES_CHECK(M[1][1] != NULL);  // <- here
  return listed();
}
