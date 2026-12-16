// expect: error out-of-bounds @ L28
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 5 (nothing reads past the length): the atom is the range (s, strlen(s) + 1), so s[n + 1] is outside it
// Pre-registered from record 0075 item 5 (Part B), before any run: out-of-bounds and permission at the marked line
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

char past(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  size_t n = my_strlen(s);
  return s[n + 1];  // <- here
}
