// expect: error invariant-preserved @ L14
// mode: c23, c++20
// twin: tests/memory/char_loop_read.c
// Pins: 0060 item 11: the invariant says the count equals i, which is false after an iteration whose byte is not v
// Pre-registered from record 0075 item 1 (Part A), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
int count_u(const unsigned char *p, int n, unsigned char v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  int i = 0;
  int hits = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= hits && hits == i)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == v) {
      hits++;
    }
    i++;
  }
  return hits;
}
