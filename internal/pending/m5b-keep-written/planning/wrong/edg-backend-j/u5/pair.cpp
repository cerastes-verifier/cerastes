#include <string_view>
#include <algorithm>
#include <numeric>
#include <utility>
#include <tuple>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int i = 0; for (int k = 0; k < 10; ++k) {} std::pair<int,int> p(++i, ++i); p.first == 1 ? 3 : n++; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);
  return n;
}
int main() { return f(1); }
