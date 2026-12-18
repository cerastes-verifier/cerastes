// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a byte >= 128 of a literal read back through plain char: EDG holds the bytes unsigned, the cell is signed, so \xff reads -1 and \x80 reads -128 (S61 (b) s61_b_highbyte); the length counts the bytes
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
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

int ff(void)
    CERASTES_ENSURES(r, r == -1)
{
  const char *p = "\xff";
  return p[0];
}

int pair(void)
    CERASTES_ENSURES(r, r == -128 + 127)
{
  return "\x80\x7f"[0] + "\x80\x7f"[1];
}

size_t length(void)
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen("\xc3\xa9" "ca" "\x66\xe9");
}

int accent(void)
    CERASTES_ENSURES(r, r == -87)
{
  return ("\xc3\xa9" "ca" "\x66\xe9")[1];
}
