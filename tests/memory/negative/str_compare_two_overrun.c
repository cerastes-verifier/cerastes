// expect: error invariant-preserved @ L27
// mode: c23, c++20
// twin: tests/memory/str_compare_two.c
// Pins: 0075 item 3 (two ghost formals): the loop condition drops a[i] != 0: at a[i] == b[i] == 0 the step leaves i <= strlen(a)
// Pre-registered from record 0075 item 3 and 6 (Part B), before any run: invariant-preserved at the marked line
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

int eq(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(a) && i <= cerastes_strlen(b))  // <- here
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] == b[i]) {
    i++;
  }
  return 1;
}
