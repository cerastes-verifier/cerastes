// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local initialized from a literal and never assigned (item 6 (iv): its root's rule at the local's offset) as a string argument
// Pre-registered from record 0075 items 6 (iv) and 10 (Part C1), before any run: verifies in both modes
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

size_t whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  const char *p = "hello";
  return my_strlen(p);
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  const char *p = &"hello"[2];
  return my_strlen(p);
}
