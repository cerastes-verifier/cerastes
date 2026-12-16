// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/char_reads_range.c
// Pins: 0060 item 4 and 0028 item 11: a function that only reads p[0..n) of unsigned char writes p[0]: the write permission check fails (the amount is below write)
// Pre-registered from record 0075 item 1 (Part A), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void put(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)n;
  p[0] = 1;  // <- here
}
