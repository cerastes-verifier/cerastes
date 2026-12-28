#include <cerastes.h>
#include <stdio.h>
#include <limits.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(BITINT_MAXWIDTH > 100000);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
