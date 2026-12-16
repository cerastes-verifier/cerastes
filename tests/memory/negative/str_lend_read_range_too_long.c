// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/str_lend_read_range.c
// Pins: 0075 items 5 and 6: the atom is the range (s, strlen(s) + 1): lending n + 2 elements is past it
// Pre-registered from record 0075 item 5 and 6 (Part B), before any run: permission at the marked line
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

int count_a(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)p;
  return n;
}

int lend_long(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 100)
    CERASTES_ENSURES(r, cerastes_string(s))
{
  size_t n = my_strlen(s);
  int b = count_a(s, (int)n + 2);  // <- here
  return b;
}
