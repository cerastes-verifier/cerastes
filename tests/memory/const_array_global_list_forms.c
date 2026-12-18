// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a braced list of constants as 0063 item 9 and Part A read them: enumerators, a constant fold of enumerators, a negated enumerator, sizeof, a character constant; each element read back at a constant index
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
enum { A = 2, B = 5 };
static const int E[5] = {A, B, A * B, -A, (int)sizeof(int)};
static const char Q[3] = {'a', 'b', 0};

int main(void)
{
  int x = E[2];
  int y = E[3];
  int z = E[4];
  char q = Q[1];
  CERASTES_CHECK(x == 10 && E[0] == 2 && E[1] == 5);
  CERASTES_CHECK(y == -2 && z == 4);
  CERASTES_CHECK(q == 98 && Q[2] == 0);
  return (int)(x - x) + (int)(y - y) + (int)(z - z) + (int)(q - q);
}
