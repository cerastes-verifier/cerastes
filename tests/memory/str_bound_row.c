// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 3 (the bound row n + 1 <= SIZE_MAX): n + 1 with n the length cannot overflow, and strlen(s) + 1 in an ensures is well formed
// Pre-registered from record 0075 item 3 (Part B), before any run: verifies in both modes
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

size_t plus_one(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) + 1)
{
  size_t n = my_strlen(s);
  size_t m = n + 1;
  return m;
}
