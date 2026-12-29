// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/range_loop_least_string.c
// Pins: a false check behind the loop, under a `requires` that makes the range non-empty: the loop's statement cuts no path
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
  CERASTES_CHECK(i < 3); // <- here
  return i;
}
