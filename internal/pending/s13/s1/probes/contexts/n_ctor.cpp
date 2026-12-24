#include "common.h"

struct view {
  int v;
  view(const stack* s)
      CERASTES_REQUIRES(cerastes::reads(*s) && cerastes::reads(*s->head))
      CERASTES_ENSURES(cerastes::reads(*s) && cerastes::reads(*s->head))
      : v(s->head->value)
  {
    int w = s->head->value;
    v = w;
  }
};

int use(const stack* s)
    CERASTES_REQUIRES(cerastes::reads(*s) && cerastes::reads(*s->head))
    CERASTES_ENSURES(r, cerastes::reads(*s) && cerastes::reads(*s->head))
{
  view x(s);
  return x.v;
}
