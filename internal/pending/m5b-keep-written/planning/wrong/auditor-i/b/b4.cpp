#include <numeric>
#include <string_view>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = (int)sizeof(((int (*)[(int)std::string_view(big, 300000).find((char)1) == -1 && std::is_constant_evaluated() ? 3 : n++])0)[0][0]); (void)x;
  return n;
}
int main() { return f(1); }
