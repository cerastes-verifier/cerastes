// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the escape forms read back exactly: \n \t \\ \" \' \a \b \f \r \v, a hex escape, an octal escape, \0 alone (one byte, length 0), the DEL byte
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

int control(void)
    CERASTES_ENSURES(r, r == 10 + 9 + 7 + 8 + 12 + 13 + 11)
{
  const char *p = "\n\t\a\b\f\r\v";
  return p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + p[6];
}

int punctuation(void)
    CERASTES_ENSURES(r, r == 92 + 34 + 39)
{
  const char *p = "\\\"\'";
  return p[0] + p[1] + p[2];
}

int numeric(void)
    CERASTES_ENSURES(r, r == 65 + 65 + 127)
{
  const char *p = "\x41\101\177";
  return p[0] + p[1] + p[2];
}

size_t zero_alone(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen("\0");
}

size_t counted(void)
    CERASTES_ENSURES(r, r == 7)
{
  return my_strlen("\n\t\a\b\f\r\v");
}
