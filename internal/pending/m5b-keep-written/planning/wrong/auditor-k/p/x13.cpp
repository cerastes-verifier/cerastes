#include <type_traits>
#include <string_view>
#include <algorithm>
#include <numeric>
#include <array>
#include <cstddef>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr int kTab[3] = {2, 3, 4};
template <class T> int zz(T n) { (void)sizeof(((int (*)[std::max(3, 4)])0)[0][0]); return n; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  // template <class T> int zz(T n) { (void)sizeof(((int (*)[std::max(3, 4)])0)[0][0]); return n; }
  
  return n;
}
int main() { return f(1); }
