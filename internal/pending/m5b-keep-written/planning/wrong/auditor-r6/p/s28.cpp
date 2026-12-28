#include <string>
#include <cerastes.h>
#include <ctime>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(std::tm);
}
int main() { return f(1); }
