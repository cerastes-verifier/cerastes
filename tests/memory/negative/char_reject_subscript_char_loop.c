// expect: rejected cerastes-char_subscripts @ L17
// mode: c23, c++20
// twin: tests/memory/char_loop_read.c
// Pins: 0075 item 1: a plain char loop variable as the index of a character range's element stays rejected (char_subscripts), the loop's own rows notwithstanding
// Pre-registered from record 0075 item 1 (Part A), before any run: rejected cerastes-char_subscripts at the marked line
#include <cerastes.h>
#include <stddef.h>
int sum(const unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  int s = 0;
  char k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n)
  CERASTES_DECREASES(n - k)
  while (k < n) {
    s += p[k];  // <- here
    k++;
  }
  return s;
}
