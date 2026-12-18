// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an element atom `cerastes_reads(s[1])` and a literal argument: `s[1]` is record 0065 item 9's range of one cell, so the literal is accepted at item 10 (c)'s read-range site; the callee returns s[1] and the caller's check of the result (98) holds
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, the re-read FIX5's issue 1), before any run: verified in both modes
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
  int v = f("abc");
  CERASTES_CHECK(v == 98);
  return v - v;
}
