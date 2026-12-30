// CH2O, p.31 (2.5.8), p.101: undefined: == with a one-past pointer of another object
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int x = 0;
  int y = 0;
  if (&x + 1 == &y) {
    return 1;
  }
  return 0;
}
