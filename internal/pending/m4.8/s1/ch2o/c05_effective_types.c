// CH2O, p.28 (2.5.5): undefined: union variant accessed through a stale pointer
#include <cerastes.h>
#include <stdlib.h>

union int_or_short {
  int x;
  short y;
};

short g(int *p, short *q)
{
  short z = *q;
  *p = 10;
  return z;
}

int main(void)
{
  union int_or_short u = {.y = 3};
  int *p = &u.x;
  short *q = &u.y;
  return g(p, q);
}
