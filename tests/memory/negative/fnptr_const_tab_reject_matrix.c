// expect: error out-of-bounds @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_global.c
// Pins: record 0078 item 7 (S15, question 1532): a `const` matrix of function pointers is read-only storage, and an index that no contract bounds is outside it
// The index of `use` is a parameter with no `requires`.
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
