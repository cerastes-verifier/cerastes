#include <cerastes.h>
#include <stdio.h>
#include <vector>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  
  return (int)(sizeof(std::vector<int>));
}
#ifndef __CERASTES__
int main(void) { printf("%d", f(1)); }
#endif
