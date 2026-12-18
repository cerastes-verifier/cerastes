// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local tied to a literal passed to the offset range `cerastes_reads_range(s + 1, 2)` (cells 1 and 2 of "abc"): the value of cell 1 is 98; a range of 4 from cell 1 is past the extent
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: verified in both modes; check of the value (98)
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s + 1, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(s + 1, 2) && r == s[1])
{
  return s[1];
}

int h(void)
{
  const char *q = "abc";
  int v = f(q);
  CERASTES_CHECK(v == 98);
  return v - v;
}
