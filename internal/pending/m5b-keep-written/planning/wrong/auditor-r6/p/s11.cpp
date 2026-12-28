#include <string>
#include <cerastes.h>
struct Q { int a; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(std::pair<Q, std::string>);
}
int main() { return f(1); }
