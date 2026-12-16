// expect: error overflow @ L18
// mode: c23, c++20
// twin: tests/memory/char_loop_read.c
// Pins: 0060 item 11, a dropped invariant conjunct: without hits <= i the counter may be INT_MAX at hits++ (the first twin of the list dropped 0 <= i, which also opens n - i to overflow: a second error, so the dropped conjunct is this one). 0 <= hits stays, so the ensures 0 <= r holds and the overflow at hits++ is the one error
// Pre-registered from record 0075 item 1 (Part A), before any run: overflow at the marked line
#include <cerastes.h>
#include <stddef.h>
int count_s(const signed char *p, int n, signed char v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  int i = 0;
  int hits = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= hits)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i] == v) {
      hits++;  // <- here
    }
    i++;
  }
  return hits;
}
