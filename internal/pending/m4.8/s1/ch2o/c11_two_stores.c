// CH2O, p.32 (2.5.9): undefined: x modified twice unsequenced
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int x = 0;
  int y = (x = 3) + (x = 4);
  return x + y;
}
