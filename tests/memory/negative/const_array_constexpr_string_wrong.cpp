// expect: error postcondition @ L26
// mode: c++20
// twin: tests/memory/const_array_constexpr_string.cpp
// Pins: the constexpr string's length claimed to be 4 fails the postcondition
// Pre-registered from record 0075 item 11 (a) (D2) (Part C2), before any run: postcondition at the marked line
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
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(S);  // <- here
}

int main()
{
  size_t n = len();
  (void)n;
  return 0;
}
