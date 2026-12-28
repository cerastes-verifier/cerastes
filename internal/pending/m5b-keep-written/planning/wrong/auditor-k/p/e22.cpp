#include <type_traits>
#include <string_view>
#include <algorithm>
#include <numeric>
#include <array>
#include <cstddef>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr int kTab[3] = {2, 3, 4};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  // offsetof(std::max_align_t, __clang_max_align_nonce1) + 3
  (void)sizeof(((int (*)[offsetof(std::max_align_t, __clang_max_align_nonce1) + 3])0)[0][0]);
  return n;
}
int main() { return f(1); }
