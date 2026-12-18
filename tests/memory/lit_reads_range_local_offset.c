// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local tied to a literal at an offset (`&"abc"[1]`) passed to `cerastes_reads_range(s + 1, 2)`: cells 2 and 3 of the literal (the value 99 and the terminator); a range of 3 from there is one cell past the extent
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: verified in both modes; check of the value (99)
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
  const char *q = &"abc"[1];
  int v = f(q);
  CERASTES_CHECK(v == 99);
  return v - v;
}
