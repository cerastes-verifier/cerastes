// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii) and (iv) (auditor-report-5, probe t6_g4.c): a local copy of a range parameter taken before the parameter is stepped (r = p; p++) is still rooted at the range: the string passed is the copy, the length at most 3
// Pre-registered from the orchestrator's message after the re-read of the encoder fixes, before any run on frozen/b2: verifies (twin: negative/str_call_range_copy_stepped_wrong_len.c)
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

size_t g(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && p[3] == 0)
    CERASTES_ENSURES(r, r <= 3)
{
  const char *r = p;
  p++;
  (void)p;
  return my_strlen(r);
}
