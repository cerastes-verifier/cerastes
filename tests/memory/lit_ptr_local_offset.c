// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local initialized from a pointer into a literal at a constant offset (&"abc"[1]): reads are relative to the offset. UNCERTAIN: item 10 names the literal as the initializer; the offset form is item 6 (i)'s argument shape
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int from_offset(void)
    CERASTES_ENSURES(r, r == 98 + 99 + 0)
{
  const char *p = &"abc"[1];
  return p[0] + p[1] + p[2];
}
