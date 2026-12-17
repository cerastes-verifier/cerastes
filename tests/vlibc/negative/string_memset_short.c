// expect: error uninitialized @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 14: `memset(a, 'x', 3)` fills three of the four cells: the read of `a[3]` is of an uninitialized cell: uninitialized at the read
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: uninitialized at the read of a[3]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


char local_fill(void)
    CERASTES_ENSURES(r, r == 'x')
{
  char a[4];
  memset(a, 'x', 3);
  return a[3];  // <- here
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
