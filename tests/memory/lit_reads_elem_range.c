// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same with the written range `cerastes_reads_range(s + 1, 1)`
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, the re-read FIX5's issue 1), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s + 1, 1))
    CERASTES_ENSURES(r, cerastes_reads_range(s + 1, 1) && r == s[1])
{
  return s[1];
}

int h(void)
{
  int v = f("abc");
  CERASTES_CHECK(v == 98);
  return v - v;
}
