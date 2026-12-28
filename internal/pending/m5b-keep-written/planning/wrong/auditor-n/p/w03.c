#include <cerastes.h>
#include <stdio.h>
struct E {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(struct E));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
