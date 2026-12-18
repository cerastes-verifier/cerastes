// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local to a character type initialized from a literal, then read at constant indices (the bytes are known to the holder: 97 98 99 and the terminator)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  const char *p = "abc";
  return p[1];
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = "abc";
  return p[3];
}

int whole(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 99)
{
  const char *p = "abc";
  return p[0] + p[1] + p[2];
}
