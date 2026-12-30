// CH2O, p.103 (6.3.3): undefined: a + 15 of int a[10]
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int a[10] = {0};
  int *p = a + 15;
  (void)p;
  return 0;
}
