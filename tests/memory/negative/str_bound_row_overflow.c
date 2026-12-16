// expect: error overflow @ L27
// mode: c23, c++20
// twin: tests/memory/str_bound_row.c
// Pins: 0075 item 3 (the bound row): only n + 1 <= SIZE_MAX is known of the length: n + 2 may overflow
// Pre-registered from record 0075 item 3 (Part B), before any run: overflow at the marked line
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

size_t plus_two(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  size_t n = my_strlen(s);
  size_t m = n + 2;  // <- here
  return m;
}
