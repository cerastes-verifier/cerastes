#include <cerastes.h>
#include <stdio.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(u8"\u00e9"));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
