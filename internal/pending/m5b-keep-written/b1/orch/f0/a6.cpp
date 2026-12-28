#include <string>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = (int*)(sizeof(std::string) - 24);
  return p == nullptr ? n : 2;
}
