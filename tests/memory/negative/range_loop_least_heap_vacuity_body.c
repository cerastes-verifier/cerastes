// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/range_loop_least_heap.c
// Pins: a false check in the loop's body, under a `requires` that makes the range non-empty: the loop's statement cuts no path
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
  p->a[1] = v;
  p->a[2] = v + 1;
  int i = 0;
  keep_slot(&p->a[1]);
  CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i) while (i < 4) {
    [[maybe_unused]] int w = p->a[i];
    CERASTES_CHECK(i != 2 || w == v); // <- here
    i++;
  }
  CERASTES_CHECK(p->a[2] == v + 1);
  abort();
}
