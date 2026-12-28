// expect: error postcondition @ L25
// expect: error postcondition @ L32
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_nested.c
// Pins: a wrong value of a nested leaf of a listed element and of a zero-filled element's nested leaf
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct inner {
  int a;
  int b;
};

struct rec {
  struct inner in;
  int n;
};

static const struct rec R[3] = {{{1, 2}, 3}, {{4, 0}, 5}};

int listed(void)
    CERASTES_ENSURES(r, r == 0)
{
  return R[0].in.b;  // <- here
}

int zero(int i)
    CERASTES_REQUIRES(i == 2)
    CERASTES_ENSURES(r, r == 1)
{
  return R[i].in.a;  // <- here
}

int main(void)
{
  return 0;
}
