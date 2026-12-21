#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct leaf { char *x; };
struct mid { struct leaf *b; };

void swap_in(struct mid *a, struct leaf *o, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_reads(*o) && cerastes_reads(*n) && a->b == o)
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_reads(*o) && cerastes_reads(*n) && a->b == n && a->b->x == cerastes_old(a->b->x));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct leaf l1 = { &y[0] };
  struct leaf l2 = { &y[0] };
  struct mid m = { &l1 };
  swap_in(&m, &l1, &l2);
  return 1;
}
