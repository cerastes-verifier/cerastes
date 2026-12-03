#include <cerastes.h>

static int ga[4] = {1, 2, 3, 4};

struct GS {
  int x;
  int y;
};

static struct GS gs = {1, 2};

int lt(void)
{
  return &ga[1] < &ga[2];
}

long diff(void)
{
  return &ga[3] - ga;
}

int members(void)
{
  return &gs.x < &gs.y;
}
