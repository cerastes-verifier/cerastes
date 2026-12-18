// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an argument at an offset with an atom offset, `f(&"abc"[2])` for `cerastes_reads(s[1])`: cell 3 of the literal is its terminator (0); `s[2]` would be cell 4, past the extent
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: verified in both modes; check of the value (0)
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(s[1]))
    CERASTES_ENSURES(r, cerastes_reads(s[1]) && r == s[1])
{
  return s[1];
}

int h(void)
{
  int v = f(&"abc"[2]);
  CERASTES_CHECK(v == 0);
  return v - v;
}
