// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iv): a pointer local initialized from a named array or from the caller's string parameter (with an offset) and never assigned: the root's rule at the local's offset
// Pre-registered from record 0075 item 6 (iv) (Part B), before any run: verifies in both modes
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

size_t via_local(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "abc";
  const char *q = buf;
  return my_strlen(q);
}

size_t via_offset_local(void)
    CERASTES_ENSURES(r, r == 2)
{
  char buf[4] = "abc";
  const char *q = buf + 1;
  return my_strlen(q);
}

size_t via_param_local(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - 1)
{
  const char *t = s + 1;
  return my_strlen(t);
}
