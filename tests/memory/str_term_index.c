// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 4 (the orchestrator's decision in part-b-build.md: cerastes_strlen is an ordinary size_t term, an element index included): s[cerastes_strlen(s)] in an ensures, a check and a loop invariant, s[cerastes_strlen(s) - 1] in an ensures
// Pre-registered from record 0075 item 4 (Part B), before any run: verifies in both modes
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

char last_nonzero(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r != 0 && r == s[cerastes_strlen(s) - 1])
{
  size_t n = my_strlen(s);
  return s[n - 1];
}

int terminator(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s[cerastes_strlen(s)] == 0 && r == 0)
{
  CERASTES_CHECK(s[cerastes_strlen(s)] == 0);
  (void)s;
  return 0;
}

size_t scan(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && s[cerastes_strlen(s)] == 0)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}
