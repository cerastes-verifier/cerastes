#include <cerastes.h>
#include <stdio.h>
union U { char c; long l; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(U));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
