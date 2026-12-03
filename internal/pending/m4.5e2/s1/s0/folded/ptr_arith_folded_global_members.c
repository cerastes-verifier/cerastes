// NO expect row yet (record 0065 item 2, "Folded forms": &gs.x < &gs.y is folded by the front end to a constant; members are different blocks: 0028 item 16's listed gap).
#include <cerastes.h>

struct GS {
  int x;
  int y;
};

static struct GS gs = {1, 2};

int members(void)
{
  return &gs.x < &gs.y;
}
