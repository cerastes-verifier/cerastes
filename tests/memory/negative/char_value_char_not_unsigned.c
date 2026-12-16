// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/char_value_ranges.c
// Pins: 0075 item 1 (plain char is signed): an element of a plain char range may be negative, so 0 <= r does not follow
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int get_c(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r == p[0])
{
  (void)n;
  return p[0];  // <- here
}
