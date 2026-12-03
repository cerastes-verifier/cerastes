// NO expect row yet (record 0065 item 2, "Folded forms": &ga[3] - ga is folded by the front end to a constant).
#include <cerastes.h>

static int ga[4] = {1, 2, 3, 4};

long diff(void)
{
  return &ga[3] - ga;
}
