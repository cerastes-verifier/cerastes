// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local assigned a literal (declared first, assigned later; reassigned; assigned on one branch): each read sees the bytes of the literal the pointer holds at that point
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int late(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p;
  p = "abc";
  return p[0];
}

int reassign(void)
    CERASTES_ENSURES(r, r == 120)
{
  const char *p = "abc";
  p = "xyz";
  return p[0];
}

int branch(int flag)
    CERASTES_ENSURES(r, (flag != 0 && r == 99) || (flag == 0 && r == 97))
{
  const char *p = "ab";
  if (flag != 0) {
    p = "cd";
  }
  return p[0];
}
