// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: int Z[8] = {1, 2}: cells 2 to 7 are zero (0063 item 4's rest, one quantified row): read at a variable index in a holder and at a constant index (C: the folded zero, rule E)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int Z[8] = {1, 2};

int at(size_t i)
    CERASTES_REQUIRES(2 <= i && i < 8)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i];
}

int main(void)
{
  int a = at(5);
  CERASTES_CHECK(a == 0);
  CERASTES_CHECK(Z[5] == 0);
  CERASTES_CHECK(Z[1] == 2);
  (void)a;
  return 0;
}
