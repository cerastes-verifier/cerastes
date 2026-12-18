// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a static const char array from a string initializer inside a function, measured by a string parameter
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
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

size_t name_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const char NAME[] = "abc";
  return my_strlen(NAME);
}

int main(void)
{
  size_t n = name_len();
  CERASTES_CHECK(n == 3);
  (void)n;
  return 0;
}
