#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <cstdlib>
#include <cstring>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3}; int b[3] = {0, 0, 0}; std::memcpy(b, a, (unsigned long)CMP * sizeof(int)); return b[1];
}
int main() { return f(1); }
