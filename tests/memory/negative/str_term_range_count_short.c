// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/str_term_range_count.c
// Pins: 0075 item 4 (a count): last_of requires reads_range(t, strlen(s) + 1); the caller's t has strlen(s) elements, one short
// Pre-registered from record 0075 item 4 and 6 (Part B), before any run: permission at the marked line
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

char last_of(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + 1))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + 1))
{
  size_t n = my_strlen(s);
  return t[n];
}

char use_short(void)
{
  char s[4] = "abc";
  char t[3] = {'x', 'y', 'z'};
  return last_of(s, t);  // <- here
}
