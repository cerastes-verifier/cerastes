// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_sites.c
// Pins: 0075 item 14: the result is claimed to be `cerastes_strlen(s) + 1`: postcondition at the return
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


size_t local_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  char s[4] = "abc";
  return strlen(s);
}

size_t range_len(const char *buf, size_t m)
    CERASTES_REQUIRES(m > 0 && cerastes_reads_range(buf, m) && buf[m - 1] == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(buf, m) && r < m)
{
  (void)m;
  return strlen(buf);
}

size_t string_len(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) + 1)
{
  return strlen(s);  // <- here
}
