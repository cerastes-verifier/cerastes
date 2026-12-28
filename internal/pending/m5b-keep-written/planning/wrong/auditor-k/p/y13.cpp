#include <string_view>
#include <algorithm>
#include <numeric>
#include <climits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  switch (n) { case 1: { int k = 0; (void)k; break; } default: break; } (void)static_cast<int>(sizeof(char[(std::string_view("a").compare("c") < -1 ? 3 : n++) + std::accumulate(big, big + 300000, 0) * 0 + (int)std::string_view("").find('a') * 0]));
  return n;
}
int main() { return f(1); }
