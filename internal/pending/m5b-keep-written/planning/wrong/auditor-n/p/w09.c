#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(1 == 1));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
