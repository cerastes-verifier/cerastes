#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n <= 100)
    CERASTES_ENSURES(r, r == n + 8)
{
  return n + static_cast<int>(sizeof(std::string_view::reverse_iterator));
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 1 + 8 ? 0 : 1; }
