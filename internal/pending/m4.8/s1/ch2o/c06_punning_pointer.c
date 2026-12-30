// CH2O, p.30 (2.5.6): undefined: punning through a pointer to a variant
#include <cerastes.h>
#include <stdlib.h>

union int_or_short {
  int x;
  short y;
};

int main(void)
{
  union int_or_short u = {.x = 3};
  short *p = &u.y;
  return *p;
}
