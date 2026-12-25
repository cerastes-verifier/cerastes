#include "h.h"
int main(void)
{
  int *p = where();
  __builtin_printf("p == &slot: %d\n", p == &slot);
  return 0;
}
