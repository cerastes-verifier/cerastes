// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0059 item 4 and 0075 item 2 over the three character types: char s[] = "abc" (size 4: the bytes 97 98 99 and the terminator), char t[4] = "abc" (an exact fit) and char u[6] = "abc" (shorter: u[3] to u[5] are zero)
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int init_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char s[] = "abc";
  char t[4] = "abc";
  char u[6] = "abc";
  CERASTES_CHECK(sizeof(s) == 4 && sizeof(t) == 4 && sizeof(u) == 6);
  CERASTES_CHECK(s[0] == 97 && s[1] == 98 && s[2] == 99 && s[3] == 0);
  CERASTES_CHECK(t[0] == 97 && t[2] == 99 && t[3] == 0);
  CERASTES_CHECK(u[0] == 97 && u[2] == 99 && u[3] == 0 && u[4] == 0 && u[5] == 0);
  return s[3] + t[3] + u[4] + u[5];
}


int init_s(void)
    CERASTES_ENSURES(r, r == 0)
{
  signed char s[] = "abc";
  signed char t[4] = "abc";
  signed char u[6] = "abc";
  CERASTES_CHECK(sizeof(s) == 4 && sizeof(t) == 4 && sizeof(u) == 6);
  CERASTES_CHECK(s[0] == 97 && s[1] == 98 && s[2] == 99 && s[3] == 0);
  CERASTES_CHECK(t[0] == 97 && t[2] == 99 && t[3] == 0);
  CERASTES_CHECK(u[0] == 97 && u[2] == 99 && u[3] == 0 && u[4] == 0 && u[5] == 0);
  return s[3] + t[3] + u[4] + u[5];
}


int init_u(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char s[] = "abc";
  unsigned char t[4] = "abc";
  unsigned char u[6] = "abc";
  CERASTES_CHECK(sizeof(s) == 4 && sizeof(t) == 4 && sizeof(u) == 6);
  CERASTES_CHECK(s[0] == 97 && s[1] == 98 && s[2] == 99 && s[3] == 0);
  CERASTES_CHECK(t[0] == 97 && t[2] == 99 && t[3] == 0);
  CERASTES_CHECK(u[0] == 97 && u[2] == 99 && u[3] == 0 && u[4] == 0 && u[5] == 0);
  return s[3] + t[3] + u[4] + u[5];
}
