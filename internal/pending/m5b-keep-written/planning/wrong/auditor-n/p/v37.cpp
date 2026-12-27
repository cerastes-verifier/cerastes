#include <cerastes.h>
#include <stdio.h>
#include <cstdlib>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(RAND_MAX);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
