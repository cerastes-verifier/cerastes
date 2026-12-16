// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 4: cerastes_strlen in each position: after the atom in a requires (n <= strlen(s)) and a caller's argument against it, in an ensures, a loop invariant, a measure, a check and ghost code
// Pre-registered from record 0075 item 4 (Part B), before any run: verifies in both modes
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

size_t at_most(const char *s, size_t n)
    CERASTES_REQUIRES(cerastes_string(s) && n <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - n)
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  CERASTES_CHECK(i == cerastes_strlen(s));
  CERASTES_GHOST(size_t g = cerastes_strlen(s));
  CERASTES_CHECK(g == i);
  return i - n;
}

size_t use_at_most(void)
    CERASTES_ENSURES(r, r == 1)
{
  char buf[4] = "abc";
  return at_most(buf, 2);
}
