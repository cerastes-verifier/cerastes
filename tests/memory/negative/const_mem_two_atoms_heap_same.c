// expect: error permission @ L41
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_two_atoms_heap.c
// Pins: one heap block for both `owns` atoms: the two halves fit into the block's `write`
// Pre-registered from record 0078 item 10 (Part M), before any run: the failing row is the first run's to confirm
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct k {
  const int v;
};

static void two(struct k *a, struct k *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b))
{
  (void)a;
  (void)b;
  CERASTES_CHECK(a != b);
}

static void mixed(struct k *a, const struct k *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_reads(*b))
{
  (void)a;
  (void)b;
  CERASTES_CHECK(a != b);
}

int main(void)
{
  struct k *p = (struct k *)malloc(sizeof(struct k));
  struct k *q = (struct k *)malloc(sizeof(struct k));
  if (p == NULL || q == NULL) {
    abort();
  }
  *(int *)&p->v = 1;
  *(int *)&q->v = 2;
  two(p, p);  // <- here
  mixed(p, q);
  free(p);
  free(q);
  return 0;  // end
}
