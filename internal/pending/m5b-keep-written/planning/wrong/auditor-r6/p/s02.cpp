#include <string>
#include <cerastes.h>
using X = std::string;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(X);
}
int main() { return f(1); }
