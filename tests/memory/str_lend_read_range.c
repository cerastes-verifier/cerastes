// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 5 and 6: a string lent to a read-range callee: the atom is the range (s, strlen(s) + 1), so counts strlen(s) and strlen(s) + 1 (the terminator included) are held, and the atom comes back
// Pre-registered from record 0075 item 5 and 6 (Part B), before any run: verifies in both modes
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
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r <= n)
{
  int i = 0;
  int hits = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= hits && hits <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == 'a') {
      hits++;
    }
    i++;
  }
  return hits;
}

int lend(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 100)
    CERASTES_ENSURES(r, cerastes_string(s) && 0 <= r)
{
  size_t n = my_strlen(s);
  int a = count_a(s, (int)n);
  int b = count_a(s, (int)n + 1);
  return a + b;
}
