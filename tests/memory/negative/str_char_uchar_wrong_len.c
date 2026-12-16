// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/str_char_types.c
// Pins: 0075 item 7 (str_fz_uchar): {200, 255, 0} of unsigned char is 2 long, 3 is claimed
// Pre-registered from record 0075 item 7 (Part B), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t len_u(const unsigned char *s)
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

size_t call_u(void)
{
  unsigned char buf[4] = {200, 255, 0, 7};
  size_t n = len_u(buf);
  CERASTES_CHECK(n == 3);  // <- here
  return n;
}
