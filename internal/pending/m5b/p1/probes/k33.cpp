#include <filesystem>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[2] = {};
  a[sizeof(std::filesystem::perm_options)] = 7;
  return a[1];
}
int main() { return f(1); }
