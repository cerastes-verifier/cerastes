// expect: error postcondition @ L20
// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/const_arr_member_rows.c
// Pins: a wrong cell of a matrix member: a listed one and a zero-filled one
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct grid {
  int g[2][3];
  int n;
};

static const struct grid S = {{{1, 2, 3}, {4}}, 9};

int listed(void)
    CERASTES_ENSURES(r, r == 4)
{
  return S.g[0][2];  // <- here
}

int zero(void)
    CERASTES_ENSURES(r, r == 4)
{
  return S.g[1][2];  // <- here
}

int main(void)
{
  return 0;
}
