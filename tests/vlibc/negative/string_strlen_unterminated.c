// expect: error out-of-bounds @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_sites.c
// Pins: 0075 item 14: the array holds no zero, so `cerastes_string` is not shown (precedent str_call_array_no_terminator.c): out-of-bounds at the call
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: out-of-bounds at the call
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


size_t local_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  char s[3] = {'a', 'b', 'c'};
  return strlen(s);  // <- here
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
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return strlen(s);
}
