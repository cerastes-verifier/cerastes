// expect: error check @ L35
// expect: error check @ L49
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_loop_owns_heap.c
// Pins: C: vacuity (`check(false)`) in the body of each heap shape
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

struct outer {
  struct item in;
  int n;
};

struct rec {
  const int tag[2];
  long n;
};

static void of_block(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *(int *)&p->id = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

static void of_array_block(struct rec *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *(int *)&p->tag[0] = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

int main(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = 4;
  p->count = 0;
  of_block(p, 2);
  free(p);
  struct rec *q = (struct rec *)malloc(sizeof(struct rec));
  if (q == NULL) {
    return 0;
  }
  *(int *)&q->tag[0] = 4;
  *(int *)&q->tag[1] = 5;
  q->n = 0;
  of_array_block(q, 2);
  free(q);
  return 0;
}
