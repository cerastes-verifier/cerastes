#include "g.h"
#include <stdio.h>
int main(void)
{
  counter = 0;
  bump();
  printf("counter == 1: %d\n", counter == 1);
  return 0;
}
