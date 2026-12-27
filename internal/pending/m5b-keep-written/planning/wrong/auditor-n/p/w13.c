#include <cerastes.h>
#include <stdio.h>
#include <limits.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(INT_WIDTH);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
