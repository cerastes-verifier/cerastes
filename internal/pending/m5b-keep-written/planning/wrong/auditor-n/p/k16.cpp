#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <string>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + __is_trivially_copyable(std::pair<int, int>) + __has_unique_object_representations(std::string); return x;
}
int main() { return f(1); }
