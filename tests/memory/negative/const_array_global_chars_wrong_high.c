// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_array_global_chars.c
// Pins: H[0] (byte E9 of a plain char string) is -23: the unsigned reading 233 fails the check
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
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
  CERASTES_CHECK(c == 233);  // <- here
  (void)a;
  return (int)(b - b) + (int)(c - c);
}
