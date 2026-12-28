#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
constexpr int a2[1] = {CMP};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[2] = {1, 2}; int b[a2[0]] = {}; b[1] = a[1]; return b[1];
}
int main() { return f(1); }
