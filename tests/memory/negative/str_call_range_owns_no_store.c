// expect: error out-of-bounds @ L26
// mode: c23, c++20
// twin: tests/long/memory/str_call_range_owns.c
// Pins: 0075 item 6 (iii): an owns_range parameter whose contents are unknown, without the store of a zero before the call: no ground term of a zero cell
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: out-of-bounds at the marked line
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

size_t no_store(char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_owns_range(buf, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(buf, m))
{
  size_t a = my_strlen(buf);  // <- here
  return a;
}
