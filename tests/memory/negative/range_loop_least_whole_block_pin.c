// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/range_loop_least_heap.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081, "Not built": a loop over a whole heap block, `malloc` of a count, after a callee kept a share of one element): the program is CORRECT and is refused. The part's count is `len(block_of(..))`, so the loop keeps the first slot's share (item 1's count is a local or a literal)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc((size_t)n * sizeof(int));
  if (p == NULL) {
    return;
  }
  p[0] = 1;
  p[1] = 2;
  keep_slot(&p[1]);
  int i = 0;
  [[maybe_unused]] int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && 0 <= s && s <= i) CERASTES_DECREASES(2 - i) while (i < 2) { // <- here
    if (i == 0) {
      s += p[0] == 7;
    }
    i++;
  }
  abort();
}
