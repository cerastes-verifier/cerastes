#include <cerastes.h>
#include <cstddef>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  std::size_t x = std::size_t{}; return (int)x;
}
int main() { return f(1); }
