// CH2O, p.103 (6.3.4): undefined: a misaligned int*
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int x = 0;
  int *p = (int *)((unsigned char *)&x + 1);
  return *p;
}
