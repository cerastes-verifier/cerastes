// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/const_array_beside_literal.c
// Pins: vacuity beside a literal (S61's ro_alias_lit_vacuity_fail): CERASTES_CHECK(false) in main after reading both fails: the two groups are satisfiable together
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: check at the marked line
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

static const char K[] = "abc";

size_t both(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = my_strlen(K);
  size_t b = my_strlen("xy");
  return a + b;
}

int main(void)
{
  size_t n = both();
  CERASTES_CHECK(n == 5);
  CERASTES_CHECK(false);  // <- here
  (void)n;
  return 0;
}
