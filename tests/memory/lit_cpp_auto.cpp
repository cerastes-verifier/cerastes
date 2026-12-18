// expect: verified
// expect: native-ok
// mode: c++20
// Pins: C++: auto deduces const char * from a literal (a pointer local to a character type); the read and the length as in C
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in C++20
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  auto p = "abc";
  return p[1];
}

size_t length(void)
    CERASTES_ENSURES(r, r == 3)
{
  auto p = "abc";
  return my_strlen(p);
}
