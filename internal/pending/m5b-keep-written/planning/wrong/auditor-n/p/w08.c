#include <cerastes.h>
#include <stdio.h>
enum G { G0 };

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(enum G));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
