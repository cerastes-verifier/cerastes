// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an assert and a static_assert (with a message) beside a literal value: the assert's expansion (record 0015) and the static_assert message are non-value sites and make no block; the one literal read makes exactly one
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <assert.h>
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

static_assert(sizeof(char) == 1, "char is one byte");

int next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  static_assert(sizeof(int) >= 2, "int is at least 16 bits");
  int y = x + 1;
  assert(y > 0 && y <= 101);
  return y;
}

size_t hello(void)
    CERASTES_ENSURES(r, r == 5)
{
  assert(1 + 1 == 2);
  return my_strlen("hello");
}
