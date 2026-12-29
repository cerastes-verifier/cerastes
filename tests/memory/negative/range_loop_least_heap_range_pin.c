// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/range_loop_least_heap.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081 item 6's time rule, clause (c): a read range beside a heap array part of its field): the program is CORRECT and is refused. Its function carries a heap array part of the range's field over the loop, so the loop keeps the first slot's share. With the least share there, Silicon's time on wrong programs of such a shape is over the plan's time rule (table T-P)
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

struct B {
  int a[4];
  int n;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(q, m) && m > 2 && m < 1000)
{
  struct B *p = (struct B *)calloc(1, sizeof(struct B));
  if (p == NULL) {
    return 0;
  }
  int s = 0;
  int i = 0;
  keep_slot(&q[1]);
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= i) CERASTES_DECREASES(4 - i) while (i < 4) { // <- here
    if (i < m && p->a[i] == q[i]) {
        s++;
      }
    i++;
  }
  free(p);
  return s;
}
