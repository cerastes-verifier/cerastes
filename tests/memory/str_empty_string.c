// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3 and 6: length 0: an array holding only a zero, a range parameter of one element, the terminator alone at buf + 3 of "abc"
// Pre-registered from record 0075 item 3 and 6 (Part B), before any run: verifies in both modes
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

size_t empty(void)
    CERASTES_ENSURES(r, r == 0)
{
  char e[1] = {0};
  return my_strlen(e);
}

size_t one_cell(const char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_reads_range(buf, m) && m == 1 && buf[0] == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(buf, m) && r == 0)
{
  (void)m;
  return my_strlen(buf);
}

size_t end_of(void)
    CERASTES_ENSURES(r, r == 0)
{
  char buf[4] = "abc";
  return my_strlen(buf + 3);
}
