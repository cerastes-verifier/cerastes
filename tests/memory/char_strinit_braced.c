// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit A's should-fix 3 (record 0075 item 2): the literal in braces, char s[] = {"abc"}, is the same initializer (C23 6.7.10 p14, C++ [dcl.init.string]), in a local of each type with the zero fill, and in a global
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int braced_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char s[] = {"abc"};
  signed char t[6] = {"ab"};
  unsigned char u[4] = {"\xff"};
  CERASTES_CHECK(sizeof(s) == 4 && s[0] == 97 && s[2] == 99 && s[3] == 0);
  CERASTES_CHECK(t[1] == 98 && t[2] == 0 && t[5] == 0);
  CERASTES_CHECK(u[0] == 255 && u[1] == 0 && u[3] == 0);
  return s[3] + t[5] + u[3];
}

static char g[] = {"abc"};

int main(void)
{
  CERASTES_CHECK(sizeof(g) == 4 && g[1] == 98 && g[3] == 0);
  (void)g[0];
  return braced_c();
}
