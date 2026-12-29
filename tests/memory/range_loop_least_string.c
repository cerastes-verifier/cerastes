// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6, a string atom (`cerastes_string(s)`) after a keeping call
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

// the same for a character cell, which no `int` range can alias
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) > 2)
{
  [[maybe_unused]] char a = s[1];
  size_t i = 0;
  keep_char(&s[1]);
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && a == s[1]) CERASTES_DECREASES(cerastes_strlen(s) - i) while (s[i] != 0) {
    CERASTES_CHECK(a == s[1]);
    i++;
  }
  CERASTES_CHECK(a == s[1]);
  return i;
}
