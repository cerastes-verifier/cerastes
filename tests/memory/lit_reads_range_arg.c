// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal as the argument of a read range (cerastes_reads_range(p, n)): the literal's extent is its bytes and the terminator, so n up to 4 for "abc"; the bytes are known to the caller
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int first_last(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int bytes(void)
    CERASTES_ENSURES(r, r == 97 + 99)
{
  return first_last("abc", 3);
}

int with_terminator(void)
    CERASTES_ENSURES(r, r == 97)
{
  return first_last("abc", 4);
}
