// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 5 (Audit B): the read atom's ensures restates no value rows, and the caller still knows the values because it keeps a share of every cell: a callee that reads a string and owns another buffer (two distinct arrays); the string's cells and its length are known after, and the owned cell holds what was stored
// Pre-registered from record 0075 item 5 and 6 (Part B), before any run: verifies in both modes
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

void clobber(const char *s, char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_range(t, 4))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns_range(t, 4) && t[0] == 'x')
{
  (void)s;
  t[0] = 'x';
}

size_t use(void)
    CERASTES_ENSURES(r, r == 3)
{
  char a[4] = "abc";
  char b[4] = "def";
  clobber(a, b);
  CERASTES_CHECK(a[0] == 'a' && a[2] == 'c' && b[0] == 'x');
  return my_strlen(a);
}
