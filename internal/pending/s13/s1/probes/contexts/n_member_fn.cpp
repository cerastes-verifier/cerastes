#include "common.h"

struct box {
  CERASTES_OWNING node* head;
  int top()
      CERASTES_REQUIRES(cerastes::reads(*this) && cerastes::reads(*head))
      CERASTES_ENSURES(r, cerastes::reads(*this) && cerastes::reads(*head))
  {
    return head->value;
  }
};

int use(box* b)
    CERASTES_REQUIRES(cerastes::reads(*b) && cerastes::reads(*b->head))
    CERASTES_ENSURES(r, cerastes::reads(*b) && cerastes::reads(*b->head))
{
  return b->top();
}
