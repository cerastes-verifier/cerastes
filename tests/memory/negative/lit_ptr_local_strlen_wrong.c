// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_strlen.c
// Pins: the length of a pointer local holding "hello" is claimed to be 6
// Pre-registered from record 0075 items 6 (iv) and 10 (Part C1), before any run: check at the marked line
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
  const char *p = "hello";
  size_t n = my_strlen(p);
  CERASTES_CHECK(n == 6);  // <- here
  (void)n;
  return 0;
}
