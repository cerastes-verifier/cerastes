// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp` of two range parameters that each end in a zero (`a[m - 1] == 0`, `b[k - 1] == 0`) and whose first byte is not zero: a result of 0 implies the first bytes are equal
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet] [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 104.6 s clean (236 s at load about 20), twin 144.8 s clean (293 s loaded); `// timeout: 900`, about three times the clean time); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 900
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int cmp_ranges(const char *a, size_t m, const char *b, size_t k)
    CERASTES_REQUIRES(m > 0 && k > 0 && cerastes_reads_range(a, m) && cerastes_reads_range(b, k) && a[m - 1] == 0 && b[k - 1] == 0 && a[0] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, m) && cerastes_reads_range(b, k) && (r != 0 || a[0] == b[0]))
{
  (void)m;
  (void)k;
  return strcmp(a, b);
}
