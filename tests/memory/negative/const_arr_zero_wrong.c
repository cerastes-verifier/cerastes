// expect: error postcondition @ L24
// expect: error postcondition @ L30
// expect: error postcondition @ L36
// mode: c23
// c-only: a `const` object without an initializer is an error in C++
// twin: tests/memory/const_arr_zero.c
// Pins: the elements of arrays without an initializer claimed nonzero: a structure's leaf, a matrix cell, a `bool`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P S[2];
static const int M[2][2];
static const bool B[2];

int leaf(void)
    CERASTES_ENSURES(r, r == 1)
{
  return S[1].y;  // <- here
}

int cell(void)
    CERASTES_ENSURES(r, r == 1)
{
  return M[1][0];  // <- here
}

int flag(void)
    CERASTES_ENSURES(r, r == 1)
{
  return B[1] ? 1 : 0;  // <- here
}

int main(void)
{
  return 0;
}
