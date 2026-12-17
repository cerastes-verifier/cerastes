// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strlen` of a local array (`"abc"` gives 3), of a range parameter whose last element is 0 (the result is below `m`) and of a string parameter (`r == cerastes_strlen(s)`), each in its own function
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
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
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return strlen(s);
}
