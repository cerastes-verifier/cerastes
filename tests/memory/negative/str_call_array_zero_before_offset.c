// expect: error out-of-bounds @ L25
// mode: c23, c++20
// twin: tests/memory/str_call_array_offsets.c
// Pins: 0075 item 6 (iii) (Audit B, a zero before the offset): {a, b, 0, d} at buf + 3 has no zero at or after the offset 3; the zero at 2 does not count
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

size_t zero_before(void)
{
  char buf[4] = {'a', 'b', 0, 'd'};
  return my_strlen(buf + 3);  // <- here
}
