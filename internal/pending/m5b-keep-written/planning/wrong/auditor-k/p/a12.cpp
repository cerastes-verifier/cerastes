#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 5; const int k = 3 + (int)std::string_view("").find('a') * 0; (void)sizeof(((int (*)[k])0)[0][0]); CERASTES_CHECK(k == 3);
  return n;
}
int main() { return f(1); }
