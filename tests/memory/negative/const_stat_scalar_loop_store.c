// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_one.c
// Pins: a store through a written cast of `&K` inside a loop: the block holds half of the cell
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 2;

int main(void)
{
  int *p = (int *)&K;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5)
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    *p = i;  // <- here
    i++;
  }
  return 0;
}
