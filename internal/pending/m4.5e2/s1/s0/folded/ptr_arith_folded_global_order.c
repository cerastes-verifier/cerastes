// NO expect row yet (record 0065 item 2, "Folded forms": the front end folds an ordering of two addresses inside one global object to an integer constant; the rule waits on edg-backend's read of what today's encoder does). To move to tests/memory/ with its rows when the rule is written.
#include <cerastes.h>

static int ga[4] = {1, 2, 3, 4};

int lt(void)
{
  return &ga[1] < &ga[2];
}
