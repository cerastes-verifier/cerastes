// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/range_loop_least_heap.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081 item 6's time rule, clause (c): a heap array part of the field that belongs to another block stands beside a heap array part of it): the program is CORRECT and is refused. With the least share there, Silicon's time on wrong programs of such a shape is over the plan's time rule (table T-P)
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

void f(int v)
    CERASTES_REQUIRES(0 <= v && v < 100)
{
  struct B *p = (struct B *)calloc(1, sizeof(struct B));
  if (p == NULL) {
    return;
  }
  struct B *q = (struct B *)calloc(1, sizeof(struct B));
  if (q == NULL) {
    free(p);
    return;
  }
  p->a[2] = v;
  q->a[2] = v + 1;
  keep_slot(&q->a[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i) while (i < 4) { // <- here
    [[maybe_unused]] int w = p->a[i] + q->a[i];
    CERASTES_CHECK(i != 2 || w == v + v + 1);
    i++;
  }
  CERASTES_CHECK(p->a[2] == v && q->a[2] == v + 1);
  free(p);
  abort();
}
