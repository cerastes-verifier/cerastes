#include <algorithm>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = (int)sizeof(char[std::is_constant_evaluated() ? std::count(big, big + 300000, 0) : n++]);
  return n;
}
int main() { return f(1); }
