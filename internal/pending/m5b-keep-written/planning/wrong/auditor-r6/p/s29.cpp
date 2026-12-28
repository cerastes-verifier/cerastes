#include <string>
#include <cerastes.h>
#include <cstdlib>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(std::div_t);
}
int main() { return f(1); }
