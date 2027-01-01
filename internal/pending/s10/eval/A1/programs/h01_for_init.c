// H01: the address of a for-init variable read after the loop
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  CERASTES_INVARIANT(p == 0)
  CERASTES_DECREASES(0)
  for (int i = 3; ; ) {
    p = &i;
    break;
  }
  return *p - 3;
}
