#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(__BIGGEST_ALIGNMENT__);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
