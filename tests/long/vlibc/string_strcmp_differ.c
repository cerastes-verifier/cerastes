// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp` of `"abc"` and `"abd"` is not 0: the first clause of `__vlibc_bytes_equal` (equal strings have equal bytes)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet] [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 435 s clean, twin 357 s clean; `// timeout: 1800`, about three times the clean time); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 1800
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int different_strings(void)
    CERASTES_ENSURES(r, r != 0)
{
  char a[4] = "abc";
  char b[4] = "abd";
  return strcmp(a, b);
}
