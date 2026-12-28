#include <cerastes.h>
#include <stdio.h>
struct P { char c; long l; short s; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(P));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
