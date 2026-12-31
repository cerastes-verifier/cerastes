// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: an X-macro table whose macro parameter is called `X`, beside a pasting macro `T##_##n`.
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
    CERASTES_ENSURES(r, r == 3)
{
  struct table t = {1, 2};
  return t.GET(row, red) + t.GET(row, blue);  // <- fails
}
