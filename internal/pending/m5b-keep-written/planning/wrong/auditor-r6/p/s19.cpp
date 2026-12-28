#include <string>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  static_assert(sizeof(std::string) == 24); return 0;
}
int main() { return f(1); }
