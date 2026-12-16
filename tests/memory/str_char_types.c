// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3, 5 and 7: the atom over the three character types (plain char and signed char share the cell field v_schar, unsigned char has v_uchar: one program prints both str_fz blocks); a byte of 128 or more is a character, not a terminator
// Pre-registered from record 0075 item 3, 5 and 7 (Part B), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

size_t len_c(const char *s)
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

size_t len_s(const signed char *s)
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

size_t call_c(void)
    CERASTES_ENSURES(r, r == 2)
{
  char buf[4] = {'a', 'b', 0, 'z'};
  return len_c(buf);
}

size_t call_s(void)
    CERASTES_ENSURES(r, r == 2)
{
  signed char buf[4] = {-1, -128, 0, 5};
  return len_s(buf);
}

size_t call_u(void)
    CERASTES_ENSURES(r, r == 2)
{
  unsigned char buf[4] = {200, 255, 0, 7};
  return len_u(buf);
}
