#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(__GXX_ABI_VERSION);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
