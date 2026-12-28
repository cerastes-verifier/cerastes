#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(0.1f + 0.2f == 0.3f);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
