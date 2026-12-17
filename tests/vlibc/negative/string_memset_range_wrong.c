// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 14: `fill` claims `s[0] == 'z'` after `memset(s, 'x', n)`: postcondition at the closing brace
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the closing brace of fill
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
    CERASTES_ENSURES(cerastes_owns_range(s, n) && (n < 1 || s[0] == 'z'))
{
  memset(s, 'x', n);
}  // <- here

void fill_prefix(char *s, size_t n, size_t m)
    CERASTES_REQUIRES(n <= m && cerastes_owns_range(s, m))
    CERASTES_ENSURES(cerastes_owns_range(s, m) && (n < 1 || s[0] == 'y'))
{
  (void)m;
  memset(s, 'y', n);
}
