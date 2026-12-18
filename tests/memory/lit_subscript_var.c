// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal subscripted at a variable index under the bound row 0 <= i < 14 (S61 (b) s61_b_index): "Hello, world!"[i] for i < 13 is not the terminator (r > 0), and a signed index 0 <= i < 4 over "abc"
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int h(size_t i)
    CERASTES_REQUIRES(i < 13)
    CERASTES_ENSURES(r, r > 0)
{
  return "Hello, world!"[i];
}

int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == 97 || r == 98 || r == 99 || r == 0)
{
  return "abc"[i];
}

int main(void)
{
  int c = h(3);
  CERASTES_CHECK(c > 0);
  (void)c;
  return 0;
}
