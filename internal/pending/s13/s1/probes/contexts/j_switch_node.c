#include "common.h"

int f(struct node *n)
    CERASTES_REQUIRES(cerastes_reads(*n))
    CERASTES_ENSURES(r, cerastes_reads(*n))
{
  switch (n->value) {
  case 0:
    return 1;
  default:
    return 0;
  }
}
