// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 2: a byte of 128 or more in a string literal: EDG holds the bytes unsigned, plain char and signed char read it as the value minus 256 (-1 for \xff, -128 for \x80), unsigned char as the byte (255, 128)
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int high_c(void)
    CERASTES_ENSURES(r, r == -1)
{
  char s[] = "\xff";
  CERASTES_CHECK(s[1] == 0);
  return s[0];
}

int high_s(void)
    CERASTES_ENSURES(r, r == -1)
{
  signed char s[] = "\xff";
  CERASTES_CHECK(s[1] == 0);
  return s[0];
}

int high_u(void)
    CERASTES_ENSURES(r, r == 255)
{
  unsigned char s[] = "\xff";
  CERASTES_CHECK(s[1] == 0);
  return s[0];
}

int pair_c(void)
    CERASTES_ENSURES(r, r == -128 + 127)
{
  char t[] = "\x80\x7f";
  return t[0] + t[1];
}

int pair_u(void)
    CERASTES_ENSURES(r, r == 128 + 127)
{
  unsigned char t[] = "\x80\x7f";
  return t[0] + t[1];
}
