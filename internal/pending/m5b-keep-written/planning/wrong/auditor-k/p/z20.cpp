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
  int a[std::string_view("c").compare("a") + 2 + (int)std::string_view("").find('a') - (int)std::string_view("").find('b')] = {}; a[3] = 1;
  return n;
}
int main() { return f(1); }
