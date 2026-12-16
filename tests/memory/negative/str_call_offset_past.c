// expect: error out-of-bounds @ L26
// mode: c23, c++20
// twin: tests/memory/str_call_offset.c
// Pins: 0075 item 6 (ii): s + i with i up to strlen(s) + 1: the row 0 <= i && i <= strlen(s) fails at i == strlen(s) + 1 (one past the terminator: a formed address, but no string starts there)
// Pre-registered from record 0075 item 6 (ii) (Part B), before any run: out-of-bounds at the marked line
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

size_t tail_past(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s) + 1)
    CERASTES_ENSURES(r, cerastes_string(s))
{
  return my_strlen(s + i);  // <- here
}
