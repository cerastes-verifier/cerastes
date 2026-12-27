#include <filesystem>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[4] = {}; a[4 - (int)sizeof(std::filesystem::perm_options)] = 7; return a[3];
}
int main() { return f(1); }
