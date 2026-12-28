#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};
#include <string>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[std::string("").capacity() + (int)std::string_view("").find('a') * 0] = {}; a[20] = 1;
  return n;
}
int main() { return f(1); }
