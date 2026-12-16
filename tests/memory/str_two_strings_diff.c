// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 5: two string parameters of different lengths keep distinct ghost formals: diff(a, b) is strlen(a) - strlen(b) (a shared formal would give 0); the caller passes arrays of lengths 4 and 1
// Pre-registered from record 0075 item 5 (Part B), before any run: verifies in both modes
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

size_t diff(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && cerastes_strlen(b) <= cerastes_strlen(a))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(a) - cerastes_strlen(b))
{
  size_t la = my_strlen(a);
  size_t lb = my_strlen(b);
  return la - lb;
}

size_t use_diff(void)
    CERASTES_ENSURES(r, r == 3)
{
  char x[5] = "abcd";
  char y[2] = "x";
  return diff(x, y);
}
