#include <string>
#include <cerastes.h>
#include <cstdlib>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  void* p = std::malloc(sizeof(std::string)); std::free(p); return 0;
}
int main() { return f(1); }
