// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0059 item 3 and 0075 item 1 (plain char is signed on every supported target): the byte 0xff stored in a plain char array is -1 (a < 0 holds), in a signed char array -1, in an unsigned char array 255 (the character constant '\xff' is not used: the encoder refuses it as a conversion, report 2's finding F-xff)
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int plain_c(void)
    CERASTES_ENSURES(r, r == -1)
{
  char a[1] = {-1};
  CERASTES_CHECK(a[0] == -1 && a[0] < 0);
  return a[0];
}

int signed_s(void)
    CERASTES_ENSURES(r, r == -1)
{
  signed char a[1] = {-1};
  return a[0];
}

int unsigned_u(void)
    CERASTES_ENSURES(r, r == 255)
{
  unsigned char a[1] = {0xff};
  return a[0];
}
