// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a const array and a string literal in one function and in main: a literal's block is unconstrained and may overlap K's in a model, so the two groups sum to at most write at a cell (no store verifies); reads of both and a string argument for each
// Pre-registered from record 0075 items 9 and 11 (b) (S61 (b)'s ro_alias_lit: K at write / 2 and a literal group) (Part C2), before any run: verifies in both modes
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
  int c = "xy"[1];
  int k = K[1];
  CERASTES_CHECK(n == 5);
  CERASTES_CHECK(c == 121 && k == 98);
  (void)n;
  return c - c + k - k;
}
