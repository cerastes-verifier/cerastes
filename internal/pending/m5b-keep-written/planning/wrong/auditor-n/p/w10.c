#include <cerastes.h>
#include <stdio.h>
#include <stddef.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(max_align_t));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
