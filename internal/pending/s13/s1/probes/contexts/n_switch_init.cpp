#include "common.h"

int f(const stack* s)
    CERASTES_REQUIRES(cerastes::reads(*s) && cerastes::reads(*s->head))
    CERASTES_ENSURES(r, cerastes::reads(*s) && cerastes::reads(*s->head))
{
  switch (int v = s->head->value; v) {
  case 0:
    return 1;
  default:
    break;
  }
  if (int w = s->head->value; w > 0) {
    return w;
  }
  return 0;
}
