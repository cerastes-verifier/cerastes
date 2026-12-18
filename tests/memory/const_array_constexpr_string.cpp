// expect: verified
// expect: native-ok
// mode: c++20
// Pins: a C++ constexpr char array from a string literal passed as a string argument
// Pre-registered from record 0075 item 11 (a) (D2) (Part C2), before any run: verifies (C++20)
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

constexpr char S[] = "abc";

size_t len()
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(S);
}

int main()
{
  size_t n = len();
  CERASTES_CHECK(n == 3);
  (void)n;
  return 0;
}
