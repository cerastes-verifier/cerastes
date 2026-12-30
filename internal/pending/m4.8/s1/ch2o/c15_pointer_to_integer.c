// CH2O, p.35 (2.6.2): undefined in CH2O: pointer to integer casts are not covered
#include <cerastes.h>
#include <stdlib.h>

#include <stdint.h>

int main(void)
{
  int x = 30;
  int y = 31;
  int *p = &x + 1;
  int *q = &y;
  intptr_t i = (intptr_t)p;
  intptr_t j = (intptr_t)q;
  return i == j;
}
