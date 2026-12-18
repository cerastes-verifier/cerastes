// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: unsigned char {200, 255, 0, 7}, signed char {-1, -128, 127} and a plain char string with a byte >= 128 ("\xe9z"): the model reads plain char as signed, so H[0] is -23; the value rows print each cell in its type's range
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const unsigned char U[4] = {200, 255, 0, 7};
static const signed char S[3] = {-1, -128, 127};
static const char H[] = "\xe9z";

int pick(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == 0 || r >= 7)
{
  return U[i];
}

int main(void)
{
  int a = pick(1);
  int b = S[1];
  int c = H[0];
  CERASTES_CHECK(U[0] == 200 && U[1] == 255);
  CERASTES_CHECK(b == -128 && S[0] == -1 && S[2] == 127);
  CERASTES_CHECK(c == -23 && H[1] == 122 && H[2] == 0);
  (void)a;
  return (int)(b - b) + (int)(c - c);
}
