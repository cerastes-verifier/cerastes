// audit B probe: a structure pointer stepped over a local array of structures; ok verifies, w fails
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int ok(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p++;
  return p->y;
}

int w(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p++;
  return p->y;
}

int beyond(void)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p += 3;
  return 0;
}
