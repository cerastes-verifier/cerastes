#include <cerastes.h>
#include <stdio.h>
struct F { int n; char d[]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(struct F));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
