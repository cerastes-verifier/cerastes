#include "common.h"

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  switch (k) {
  case 1:
    return s->head->value;
  case 2:
    k = s->head->value;
    break;
  default:
    switch (s->head->value) {
    case 0:
      return 0;
    default:
      break;
    }
  }
  return k;
}
