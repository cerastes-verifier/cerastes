// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0059 items 3 and 4 over the three character types (item 1): a local array with an initializer list, an element read and written, the sum of the three elements (the unsigned char sum reaches 255)
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int local_c(void)
    CERASTES_ENSURES(r, r == 37)
{
  char a[3] = {10, 20, 30};
  a[2] = 7;
  CERASTES_CHECK(a[2] == 7 && a[0] == 10);
  return a[0] + a[1] + a[2];
}


int local_s(void)
    CERASTES_ENSURES(r, r == -66)
{
  signed char a[3] = {-100, 27, 0};
  a[2] = 7;
  CERASTES_CHECK(a[2] == 7 && a[0] == -100);
  return a[0] + a[1] + a[2];
}


int local_u(void)
    CERASTES_ENSURES(r, r == 255)
{
  unsigned char a[3] = {200, 48, 0};
  a[2] = 7;
  CERASTES_CHECK(a[2] == 7 && a[0] == 200);
  return a[0] + a[1] + a[2];
}

int main(void)
{
  int a = local_c();
  int b = local_s();
  int c = local_u();
  return a - 37 + (b + 66) + (c - 255);
}
