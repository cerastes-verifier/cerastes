#include <string>
#include <cerastes.h>
#include <filesystem>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(std::filesystem::perm_options);
}
int main() { return f(1); }
