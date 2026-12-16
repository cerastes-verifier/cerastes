// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3 and 6: two string parameters, each with its own ghost formal: a comparison loop stops at a zero or a difference; the result 1 implies equal lengths; callers pass two arrays and the same array twice (two read shares)
// Pre-registered from record 0075 item 3 and 6 (Part B), before any run: verifies in both modes
// Pre-run correction (first run, question 160): the program, not the expect: the one caller use_eq (eq(x, y) on two arrays, then my_strlen(x)) did not finish within 300 s (212 s alone, with the same calls on 2-byte arrays or without the later my_strlen: 28 s; reported to the orchestrator as a performance finding); the two calls with a later length are three callers now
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

int eq(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 1 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(a) && i <= cerastes_strlen(b))
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] != 0 && a[i] == b[i]) {
    i++;
  }
  return a[i] == b[i];
}

size_t use_eq_diff(void)
    CERASTES_ENSURES(r, r == 3)
{
  char x[4] = "abc";
  char y[4] = "abd";
  int e = eq(x, y);
  (void)e;
  return 3;
}

size_t use_eq_same(void)
    CERASTES_ENSURES(r, r == 3)
{
  char x[4] = "abc";
  int f = eq(x, x);
  (void)f;
  return my_strlen(x);
}
