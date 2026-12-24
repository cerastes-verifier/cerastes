#include "common.h"

CERASTES_PURE int hv(const stack& s)
    CERASTES_REQUIRES(cerastes::reads(s) && cerastes::reads(*s.head))
    CERASTES_DECREASES(0)
{
  return s.head->value;
}
