#include <cerastes.h>
#include <stdio.h>
#include <csetjmp>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(std::jmp_buf));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
