// CH2O, p.25 (2.5.1): undefined: the second test of p is on a dangling pointer. Note: the thesis jumps back with a goto, which cerastes does not support: the block ends the lifetime here
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int *p = NULL;
  {
    int j = 10;
    p = &j;
  }
  if (p) {
    return (*p);
  }
  return 0;
}
