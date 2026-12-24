#include "common.h"

CERASTES_PURE int hv(const struct stack *const *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(**s) && cerastes_reads(*(*s)->head))
    CERASTES_DECREASES(0)
{
  return (*s)->head->value;
}
