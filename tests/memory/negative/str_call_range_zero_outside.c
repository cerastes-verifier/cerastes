// expect: error out-of-bounds @ L26
// mode: c23, c++20
// twin: tests/memory/str_call_range_reads.c
// Pins: 0075 item 6 (iii): the contract says buf[m - 1] is not zero: a terminator, if any, is outside the held range [0, m)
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

size_t rp(const char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_reads_range(buf, m) && 2 <= m && buf[m - 1] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(buf, m) && true)
{
  size_t a = my_strlen(buf);  // <- here
  return a;
}
