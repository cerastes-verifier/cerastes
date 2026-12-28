#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  
# 1 "/usr/include/stdio.h" 1 3
(void)sizeof(((int (*)[({ int i = 0; for (int k = 0; k < 10; ++k) {} std::max(++i * 10, ++i) == 10 ? 3 : n++; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);
  return n;
}
int main() { return f(1); }
