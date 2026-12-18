// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a unit without main (a library file): functions that name literals hold their atoms from their own requires, a function nobody calls included
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: verifies in both modes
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

size_t greeting_length(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen("hello");
}

int first_letter(void)
    CERASTES_ENSURES(r, r == 104)
{
  const char *p = "hello";
  return p[0];
}

int never_called(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r > 0)
{
  return "xyz"[i];
}
