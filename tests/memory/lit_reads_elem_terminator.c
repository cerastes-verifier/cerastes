// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `cerastes_reads(s[3])` reads the terminator of "abc" (cell 3 of 4): the result is 0
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, the re-read FIX5's issue 1), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(s[3]))
    CERASTES_ENSURES(r, cerastes_reads(s[3]) && r == s[3])
{
  return s[3];
}

int h(void)
{
  int v = f("abc");
  CERASTES_CHECK(v == 0);
  return v - v;
}
