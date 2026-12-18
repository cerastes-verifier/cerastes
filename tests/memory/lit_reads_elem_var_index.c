// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a variable index in an element atom, `cerastes_reads(s[i])` with `i` a parameter and `0 <= i` required: `f("abc", 3)` reads the terminator (0); `f("abc", 4)` is past the extent
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: verified in both modes; check of the value (0)
#include <cerastes.h>
#include <stddef.h>
int f(const char *s, int i)
    CERASTES_REQUIRES(0 <= i && cerastes_reads(s[i]))
    CERASTES_ENSURES(r, cerastes_reads(s[i]) && r == s[i])
{
  return s[i];
}

int h(void)
{
  int v = f("abc", 3);
  CERASTES_CHECK(v == 0);
  return v - v;
}
