#include <cerastes.h>
#include <stdio.h>
#include <climits>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(CHAR_MIN);
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
