#include <string>
#include <cerastes.h>
#include <climits>
#include <limits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)std::numeric_limits<std::string::size_type>::digits;
}
int main() { return f(1); }
