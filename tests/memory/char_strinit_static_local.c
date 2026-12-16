// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0063 items 7 and 9 and 0075 item 2 over the three character types: a static local array of each type initialized from a string literal: in main its values are the literal's bytes (the entry is the program's start), in a function its entry value is unknown (it is rewritten before it is read) and its size is known
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int local_static_c(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == 0)
{
  static char s[] = "abc";
  CERASTES_CHECK(sizeof(s) == 4);
  s[i] = 0;
  return s[i];
}


int local_static_s(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == 0)
{
  static signed char s[] = "abc";
  CERASTES_CHECK(sizeof(s) == 4);
  s[i] = 0;
  return s[i];
}


int local_static_u(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == 0)
{
  static unsigned char s[] = "abc";
  CERASTES_CHECK(sizeof(s) == 4);
  s[i] = 0;
  return s[i];
}

int main(void)
{
  static char c[] = "abc";
  static signed char s[4] = "abc";
  static unsigned char u[6] = "abc";
  CERASTES_CHECK(c[0] == 97 && c[2] == 99 && c[3] == 0);
  CERASTES_CHECK(s[1] == 98 && s[3] == 0);
  CERASTES_CHECK(u[2] == 99 && u[3] == 0 && u[5] == 0);
  CERASTES_CHECK(sizeof(c) == 4 && sizeof(s) == 4 && sizeof(u) == 6);
  (void)c[0];
  (void)s[0];
  (void)u[0];
  int a = local_static_c(0);
  int b = local_static_s(1);
  int d = local_static_u(3);
  return a + b + d;
}
