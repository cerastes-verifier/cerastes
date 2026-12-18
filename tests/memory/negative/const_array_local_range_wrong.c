// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_array_local_range.c
// Pins: the string local "abc" has length 3: claimed 4 fails the check
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: check at the marked line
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

int main(void)
{
  const char s[] = "abc";
  size_t n = my_strlen(s);
  CERASTES_CHECK(n == 4);  // <- here
  (void)n;
  return 0;
}
