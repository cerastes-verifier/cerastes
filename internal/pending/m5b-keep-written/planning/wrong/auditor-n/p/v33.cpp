#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)((int)1e10);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
