// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 12 and 14: `memset` on a local (uninitialized) array then a read of its last cell, on a range parameter (`s[0]` is the filled byte), and on the first `n` bytes of a longer owned range (only `s[0]` is claimed; nothing is claimed of the tail)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char local_fill(void)
    CERASTES_ENSURES(r, r == 'x')
{
  char a[4];
  memset(a, 'x', 4);
  return a[3];
}

void fill(char *s, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(s, n))
    CERASTES_ENSURES(cerastes_owns_range(s, n) && (n < 1 || s[0] == 'x'))
{
  memset(s, 'x', n);
}

void fill_prefix(char *s, size_t n, size_t m)
    CERASTES_REQUIRES(n <= m && cerastes_owns_range(s, m))
    CERASTES_ENSURES(cerastes_owns_range(s, m) && (n < 1 || s[0] == 'y'))
{
  (void)m;
  memset(s, 'y', n);
}
