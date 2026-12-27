#include <cerastes.h>
#include <stdio.h>
#include <cstddef>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(alignof(std::max_align_t));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
