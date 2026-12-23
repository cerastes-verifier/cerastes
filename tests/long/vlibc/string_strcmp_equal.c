// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp` of two equal local strings is 0: the converse of `__vlibc_bytes_equal` over `strlen(a)` bytes and the equal lengths
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet] [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 215 s clean, twin 276 s clean (both timed out at 300 s loaded); `// timeout: 900`); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 1800
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int equal_strings(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = "abc";
  char b[4] = "abc";
  return strcmp(a, b);
}
