// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_x_table.c
// Pins: the twin of config_differ_ordinary_x_table: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>

#define LIST(X) X(red) X(blue)
#define ROW(n) int row_##n;
#define GET(T, n) T##_##n

struct table
{
  LIST(ROW)
};

int main(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct table t = {1, 2};
  return t.GET(row, red) + t.GET(row, blue);  // <- fails
}
