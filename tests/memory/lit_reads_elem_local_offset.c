// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local tied to a literal at an offset (`const char *q = &"abc"[1]`, cells "bc" and the terminator) passed to `cerastes_reads(s[1])`: cell 2 of the literal (99); `s[3]` is cell 4, past the extent
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: verified in both modes; check of the value (99)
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
  const char *q = &"abc"[1];
  int v = f(q);
  CERASTES_CHECK(v == 99);
  return v - v;
}
