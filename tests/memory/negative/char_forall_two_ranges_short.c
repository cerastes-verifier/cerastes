// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/char_forall_two_ranges.c
// Pins: 0061 item 6, a weakened precondition: the requires covers n - 1 bytes, the last one a[n - 1] - b[n - 1] is not equal
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_u(int i, const unsigned char *a, const unsigned char *b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}

int diff_u(const unsigned char *a, const unsigned char *b, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && n > 0 && cerastes_forall(same_at_u, a, b, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == 0)
{
  return a[n - 1] - b[n - 1];  // <- here
}
