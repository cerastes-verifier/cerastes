#include <cerastes.h>
#include <stdio.h>
enum EE { A, B };

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(EE));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
