#include "common.h"

constexpr int f(const stack* s)
    CERASTES_REQUIRES(cerastes::reads(*s) && cerastes::reads(*s->head))
    CERASTES_ENSURES(r, cerastes::reads(*s) && cerastes::reads(*s->head))
{
  return s->head->value;
}
