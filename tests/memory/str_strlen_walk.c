// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 4 and 5, 0065 item 13: strlen with a walking pointer stepped by ++, its bound stated as a counter (q == s + i, i <= strlen(s)); the result as the counter and as the pointer difference (size_t)(q - s)
// Pre-registered from record 0075 item 4 and 5 (Part B), before any run: verifies in both modes
// Pre-run correction (first run, question 160): the program, not the expect: walk_diff's (size_t)(q - s) reported the signed-difference overflow row (unbounded strlen), so its requires bounds the length by 1000
#include <cerastes.h>
#include <stddef.h>

size_t walk(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  const char *q = s;
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && q == s + i)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (*q != 0) {
    q++;
    i++;
  }
  return i;
}

size_t walk_diff(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 1000)
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  const char *q = s;
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && q == s + i)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (*q != 0) {
    q++;
    i++;
  }
  (void)i;
  return (size_t)(q - s);
}
