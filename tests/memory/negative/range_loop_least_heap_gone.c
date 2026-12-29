// expect: error permission @ L52
// mode: c23, c++20
// twin: tests/memory/range_loop_least_heap.c
// Pins: an element of the heap array part is given away whole (`take`) before the loop: no least share is taken where a slot holds nothing (record 0081 item 6), so the loop holds today's amount and its entry fails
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

// the same for a character cell, which no `int` range can alias
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

// takes its cell whole and gives back the liveness cell only
void take(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void f(int v, const char *c)
    CERASTES_REQUIRES(0 <= v && v < 100 && cerastes_reads(*c))
{
  struct B *p = (struct B *)calloc(1, sizeof(struct B));
  if (p == NULL) {
    return;
  }
  p->a[1] = v;
  p->a[2] = v + 1;
  int i = 0;
  keep_char(c);
  take(&p->a[2]);
  CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i) while (i < 4) { // <- here
    [[maybe_unused]] int w = p->a[i];
    i++;
  }
  abort();
}
